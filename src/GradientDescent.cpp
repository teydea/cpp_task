#include "GradientDescent.h"
#include <cmath>

GradientDescent::GradientDescent(double alpha, double h)
    : alpha_(alpha), h_(h) {}

OptimizationResult GradientDescent::optimize(
    const Function& func, const Domain& domain,
    const Vector& x0, StopCriterion& crit)
{
    OptimizationResult res;
    Vector x = domain.clip(x0);
    double f = func.value(x);
    res.history.push_back(x);

    Vector x_prev = x;
    double f_prev = f;

    for (int iter = 1; ; ++iter) {
        Vector g = func.gradient(x, h_);

        double step = alpha_;
        Vector x_new;
        double f_new = f;
        bool accepted = false;

        for (int guard = 0; guard < 60; ++guard) {
            x_new = x;
            for (size_t i = 0; i < x.size(); ++i)
                x_new[i] -= step * g[i];
            x_new = domain.clip(x_new);
            f_new = func.value(x_new);
            if (f_new < f) { accepted = true; break; }
            step *= 0.5;
        }

        if (accepted) {
            x_prev = x; f_prev = f;
            x = x_new; f = f_new;
        }

        res.history.push_back(x);

        if (crit.stop(iter, f, f_prev, x, x_prev)) {
            res.iters = iter;
            break;
        }
    }

    res.x = x; res.f = f;
    return res;
}