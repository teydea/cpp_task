#include "GradientDescent.h"
#include <cmath>
#include <stdexcept>

OptimizationResult GradientDescent::optimize(
    const Function& func,
    const Domain& domain,
    const Vector& x0,
    const std::vector<std::shared_ptr<StopCriterion>>& rules,
    ProgressHook hook)
{
    if (rules.empty()) {
        throw std::invalid_argument("GradientDescent needs at least one stop criterion");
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

    for (int iter = 1; ; ++iter) {
        x_prev = x;
        f_prev = f;
        Vector g = func.gradient(x, h_);
        double nrm = 0.0;
        for (double v : g) nrm += v * v;
        nrm = std::sqrt(nrm);

        bool improved = false;
        if (nrm > 1e-14) {
            Vector dir(g.size(), 0.0);
            for (std::size_t i = 0; i < g.size(); ++i) dir[i] = -g[i] / nrm;

            double step = line_search_.findStep(func, domain, x, dir, f);
            if (step > 0.0) {
                Vector xn = x;
                for (std::size_t i = 0; i < xn.size(); ++i) xn[i] += step * dir[i];
                xn = domain.clip(xn);
                double fn = func.value(xn);
                if (fn < f) {
                    x = std::move(xn);
                    f = fn;
                    improved = true;
                }
            }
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
        if (!improved) {
            result.x = x;
            result.f = f;
            result.iters = iter;
            result.reason = "no improving step";
            return result;
        }
    }
}
