#include "OptimizationApp.h"
#include "PlotWidget.h"

#include <QApplication>
#include <QComboBox>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QScrollArea>
#include <QSpinBox>
#include <QVBoxLayout>

#include <atomic>
#include <cmath>
#include <stdexcept>
#include <thread>

namespace {
class CancelCriterion final : public StopCriterion {
public:
    std::atomic<bool> requested{false};
    bool should_stop(const Snapshot&) const override { return requested.load(); }
    std::string describe() const override { return "cancelled"; }
};

class Parameters : public QWidget {
    QFormLayout* form = new QFormLayout(this);
    QComboBox* function = new QComboBox;
    QComboBox* method = new QComboBox;
    QLineEdit *x, *y, *xmin, *xmax, *ymin, *ymax, *a, *b;
    QLineEdit *step, *precision, *h, *probability, *radius, *ftol, *xtol;
    QSpinBox *iterations, *seed;

    QLineEdit* field(const QString& name, double value) {
        auto* edit = new QLineEdit(QString::number(value));
        edit->setAccessibleName(name);
        form->addRow(name, edit);
        return edit;
    }

    QSpinBox* integer(const QString& name, int value, int minimum) {
        auto* spin = new QSpinBox;
        spin->setRange(minimum, INT_MAX);
        spin->setValue(value);
        form->addRow(name, spin);
        return spin;
    }

    static double number(QLineEdit* edit) {
        bool ok;
        const double value = edit->text().toDouble(&ok);
        if (!ok || !std::isfinite(value))
            throw std::invalid_argument("Invalid number: " + edit->accessibleName().toStdString());
        return value;
    }

public:
    Parameters() {
        const Settings s;
        function->addItems({"Rosenbrock", "Sphere", "Linear"});
        method->addItems({"Gradient descent", "Random search"});
        form->addRow("Function", function);
        a = field("Coefficient a", s.coefficients[0]);
        b = field("Coefficient b", s.coefficients[1]);
        form->addRow("Method", method);
        form->addRow(new QLabel("<b>Start and bounds</b>"));
        x = field("Start x", s.start[0]);
        y = field("Start y", s.start[1]);
        xmin = field("Minimum x", s.lower[0]);
        xmax = field("Maximum x", s.upper[0]);
        ymin = field("Minimum y", s.lower[1]);
        ymax = field("Maximum y", s.upper[1]);
        form->addRow(new QLabel("<b>Search parameters</b>"));
        step = field("Max step", s.maxStep);
        precision = field("Step precision", s.precision);
        h = field("Gradient h", s.h);
        probability = field("Local probability", s.probability);
        radius = field("Local radius", s.radius);
        seed = integer("Seed", s.seed, 0);
        form->addRow(new QLabel("<b>Stopping rules</b>"));
        iterations = integer("Iteration limit", s.iterations, 1);
        ftol = field("Function tolerance", s.fTolerance);
        xtol = field("Step tolerance", s.xTolerance);
        form->addRow(new QLabel("0 disables a tolerance."));

        auto refresh = [this] {
            const bool linear = function->currentIndex() == 2;
            form->setRowVisible(a, linear);
            form->setRowVisible(b, linear);
            const bool gradient = method->currentIndex() == 0;
            for (auto* edit : {step, precision, h}) form->setRowVisible(edit, gradient);
            form->setRowVisible(probability, !gradient);
            form->setRowVisible(radius, !gradient);
            form->setRowVisible(seed, !gradient);
        };
        connect(function, &QComboBox::currentIndexChanged, this, refresh);
        connect(method, &QComboBox::currentIndexChanged, this, refresh);
        refresh();
    }

    void setStart(double px, double py) {
        x->setText(QString::number(px, 'g', 17));
        y->setText(QString::number(py, 'g', 17));
    }

    Settings settings() const {
        Settings s;
        s.objective = static_cast<Objective>(function->currentIndex());
        s.method = static_cast<Method>(method->currentIndex());
        s.start = {number(x), number(y)};
        s.lower = {number(xmin), number(ymin)};
        s.upper = {number(xmax), number(ymax)};
        if (s.objective == Objective::Linear) s.coefficients = {number(a), number(b)};
        if (s.method == Method::Gradient) {
            s.maxStep = number(step);
            s.precision = number(precision);
            s.h = number(h);
        } else {
            s.probability = number(probability);
            s.radius = number(radius);
            s.seed = seed->value();
        }
        s.iterations = iterations->value();
        s.fTolerance = number(ftol);
        s.xTolerance = number(xtol);
        return s;
    }

    QString title() const {
        QString name = function->currentText();
        if (function->currentIndex() == 2)
            name += QString("  (%1)x + (%2)y").arg(a->text(), b->text());
        return name + "  /  " + method->currentText();
    }
};

class Window : public QWidget {
    Parameters* parameters = new Parameters;
    PlotWidget* plot = new PlotWidget;
    QPushButton* stop = new QPushButton("Stop");
    QLabel* error = new QLabel;
    std::shared_ptr<CancelCriterion> cancel;
    std::thread worker;

    void finishWorker() {
        if (cancel) cancel->requested = true;
        if (worker.joinable()) worker.join();
    }

    void start() {
        try {
            const auto s = parameters->settings();
            auto function = s.makeFunction();
            finishWorker();
            error->clear();
            const auto title = parameters->title();
            setWindowTitle("Optimization - " + title);
            plot->setSurface(s.lower, s.upper, *function, title);
            const int id = plot->beginRun(s.start[0], s.start[1], function->value(s.start));
            cancel = std::make_shared<CancelCriterion>();
            worker = std::thread([this, s, id, flag = cancel, f = std::move(function)] {
                std::vector<QPointF> batch;
                auto flush = [&] {
                    if (batch.empty()) return;
                    QMetaObject::invokeMethod(this, [this, id, points = std::move(batch)] {
                        plot->addPoints(points, id);
                    }, Qt::QueuedConnection);
                    batch.clear();
                };
                try {
                    const auto result = runOptimization(s, *f, [&](const Snapshot& snap) {
                        if (!snap.improved) return;
                        batch.emplace_back(snap.x[0], snap.x[1]);
                        if (batch.size() == 64) flush();
                    }, flag);
                    flush();
                    QMetaObject::invokeMethod(this, [this, id, flag, value = result.f,
                        steps = result.iters, reason = QString::fromStdString(result.reason)] {
                        if (flag != cancel) return;
                        plot->setResult(value, steps, reason, id);
                        stop->setEnabled(false);
                    }, Qt::QueuedConnection);
                } catch (const std::exception& e) {
                    QMetaObject::invokeMethod(this, [this, flag, message = QString(e.what())] {
                        if (flag != cancel) return;
                        error->setText(message);
                        stop->setEnabled(false);
                    }, Qt::QueuedConnection);
                }
            });
            stop->setEnabled(true);
        } catch (const std::exception& e) {
            error->setText(e.what());
        }
    }

public:
    Window() {
        auto* layout = new QHBoxLayout(this);
        auto* panel = new QVBoxLayout;
        auto* scroll = new QScrollArea;
        scroll->setWidget(parameters);
        scroll->setWidgetResizable(true);
        scroll->setMinimumWidth(310);
        panel->addWidget(scroll);
        error->setWordWrap(true);
        error->setTextFormat(Qt::PlainText);
        panel->addWidget(error);
        auto* buttons = new QHBoxLayout;
        auto* run = new QPushButton("Run");
        buttons->addWidget(run);
        buttons->addWidget(stop);
        panel->addLayout(buttons);
        layout->addLayout(panel);
        layout->addWidget(plot, 1);
        connect(run, &QPushButton::clicked, this, &Window::start);
        connect(stop, &QPushButton::clicked, this, [this] { cancel->requested = true; });
        plot->setStartCallback([this](double x, double y) {
            parameters->setStart(x, y);
            start();
        });
        resize(1100, 750);
        start();
    }

    ~Window() override { finishWorker(); }
};
}

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    Window window;
    window.show();
    return app.exec();
}
