#include "RandomSearch.h"
#include <stdexcept>

OptimizationResult RandomSearch::optimize(
    const Function& func,
    const Domain& domain,
    const Vector& x0,
    const std::vector<std::shared_ptr<StopCriterion>>& rules,
    ProgressHook hook)
{
    if (rules.empty()) {
        throw std::invalid_argument("RandomSearch needs at least one stop criterion");
    }

    OptimizationResult result;
    Vector x = domain.clip(x0);
    double f = func.value(x);
    result.history.push_back(x);

    Vector x_prev = x;
    double f_prev = f;

    Snapshot snap{ x, x_prev, f, f_prev, 0, false };
    if (hook) hook(snap);
    for (auto& rule : rules) {
        if (rule->should_stop(snap)) {
            result.x = x;
            result.f = f;
            result.reason = rule->describe();
            return result;
        }
    }

    std::uniform_real_distribution<double> u(0.0, 1.0);

    for (int iter = 1; ; ++iter) {
        Vector y = (u(rng_) < p_)
            ? domain.sampleLocal(x, delta_, rng_)
            : domain.sampleUniform(rng_);
        double fy = func.value(y);

        bool improved = false;
        if (fy < f) {
            x_prev = x;
            f_prev = f;
            x = std::move(y);
            f = fy;
            improved = true;
        }

        result.history.push_back(x);
        snap = { x, x_prev, f, f_prev, iter, improved };
        if (hook) hook(snap);

        for (auto& rule : rules) {
            if (rule->should_stop(snap)) {
                result.x = x;
                result.f = f;
                result.iters = iter;
                result.reason = rule->describe();
                return result;
            }
        }
    }
}