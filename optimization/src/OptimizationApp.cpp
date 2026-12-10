#include "OptimizationApp.h"

#include <QApplication>
#include <QMetaObject>

#include <atomic>
#include <exception>
#include <iostream>
#include <memory>
#include <thread>
#include <vector>

#include "Domain.h"
#include "GradientDescent.h"
#include "LineSearch.h"
#include "PlotWidget.h"
#include "StopCriterion.h"
#include "TestFunctions.h"

namespace {
class CancelCriterion final : public StopCriterion {
public:
    explicit CancelCriterion(const std::atomic<bool>& flag) : flag_(flag) {}

    bool should_stop(const Snapshot&) const override { return flag_.load(); }
    std::string describe() const override { return "cancelled"; }

private:
    const std::atomic<bool>& flag_;
};
}

int runOptimizationApp(int argc, char** argv) {
    QApplication app(argc, argv);

    Rosenbrock rb(2);
    ClosedRectangle box(2, { -10.0, -10.0 }, { 10.0, 10.0 });
    Vector x0 = { 3.0, -4.0 };

    FibonacciLineSearch fib(0.5, 1e-8);
    GradientDescent gd(fib, 1e-6);

    PlotWidget widget(box.lower(), box.upper());
    widget.setWindowTitle("Gradient Descent");
    widget.resize(700, 700);
    widget.show();

    std::atomic<bool> cancel{ false };
    std::vector<std::shared_ptr<StopCriterion>> rules{
        std::make_shared<CancelCriterion>(cancel),
        std::make_shared<MaxIterations>(10000)
    };
    std::atomic<int> exitCode{ 0 };

    std::thread worker([&]() {
        try {
            ProgressHook hook = [&](const Snapshot& snap) {
                QMetaObject::invokeMethod(&widget, [&widget, x = snap.x]() {
                    widget.addPoint(x[0], x[1]);
                }, Qt::QueuedConnection);

                if (snap.iter == 0) {
                    QMetaObject::invokeMethod(&widget, [&widget, f = snap.f]() {
                        widget.setWindowTitle(
                            QString("Gradient Descent  f=%1").arg(f, 0, 'g', 6));
                    }, Qt::QueuedConnection);
                }
            };

            const auto result = gd.optimize(rb, box, x0, rules, hook);
            std::cout << "Result: x=(" << result.x[0] << ", " << result.x[1] << ")"
                << ", f=" << result.f << ", iters=" << result.iters
                << ", reason=" << result.reason << std::endl;
        }
        catch (const std::exception& e) {
            std::cerr << "Optimization failed: " << e.what() << std::endl;
            exitCode.store(1);
        }
        QMetaObject::invokeMethod(&app, &QApplication::quit, Qt::QueuedConnection);
    });

    app.exec();
    cancel.store(true);
    worker.join();
    return exitCode.load();
}
