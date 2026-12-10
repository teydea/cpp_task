#include "OptimizationApp.h"

#include <QApplication>
#include <QMetaObject>

#include <atomic>
#include <exception>
#include <iostream>
#include <memory>
#include <thread>
#include <utility>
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

    Sphere rb(2);
    ClosedRectangle box(2, { -10.0, -10.0 }, { 10.0, 10.0 });
    FibonacciLineSearch fib(0.5, 1e-8);
    GradientDescent gd(fib, 1e-6);

    PlotWidget widget(box.lower(), box.upper(), rb);
    widget.setWindowTitle("Gradient Descent - Rosenbrock");
    widget.resize(850, 760);

    std::atomic<bool> cancel{ false };
    std::vector<std::shared_ptr<StopCriterion>> rules{
        std::make_shared<CancelCriterion>(cancel),
        std::make_shared<MaxIterations>(10000)
    };
    std::atomic<int> exitCode{ 0 };
    std::thread worker;

    auto startRun = [&](Vector x0) {
        cancel.store(true);
        if (worker.joinable()) worker.join();
        cancel.store(false);
        exitCode.store(0);
        const int runId = widget.beginRun(x0[0], x0[1], rb.value(x0));

        worker = std::thread([&, x0 = std::move(x0), runId]() {
            std::vector<QPointF> batch;
            auto flush = [&]() {
                if (batch.empty()) return;
                auto points = std::move(batch);
                batch.clear();
                QMetaObject::invokeMethod(&widget,
                    [&widget, points = std::move(points), runId]() {
                        widget.addPoints(points, runId);
                    }, Qt::QueuedConnection);
            };

            try {
                ProgressHook hook = [&](const Snapshot& snap) {
                    if (snap.iter == 0) return; // beginRun already drew the start.
                    batch.emplace_back(snap.x[0], snap.x[1]);
                    if (batch.size() >= 64) flush();
                };

                const auto result = gd.optimize(rb, box, x0, rules, hook);
                flush();
                QMetaObject::invokeMethod(&widget, [&widget, result, runId]() {
                    widget.setResult(result.f, result.iters,
                        QString::fromStdString(result.reason), runId);
                }, Qt::QueuedConnection);
                std::cout << "Result: x=(" << result.x[0] << ", " << result.x[1] << ")"
                    << ", f=" << result.f << ", iters=" << result.iters
                    << ", reason=" << result.reason << std::endl;
            }
            catch (const std::exception& e) {
                std::cerr << "Optimization failed: " << e.what() << std::endl;
                exitCode.store(1);
                const QString message = QString("Error: %1").arg(e.what());
                QMetaObject::invokeMethod(&widget, [&widget, message, runId]() {
                    widget.setResult(0.0, 0, message, runId);
                }, Qt::QueuedConnection);
            }
        });
    };

    widget.setStartCallback([&](double x, double y) { startRun({ x, y }); });
    widget.show();
    startRun({ 3.0, -4.0 });

    app.exec();
    cancel.store(true);
    if (worker.joinable()) worker.join();
    return exitCode.load();
}
