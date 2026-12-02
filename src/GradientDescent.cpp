#include "LineSearch.h"
#include "GradientDescent.h"
#include <cmath>

GradientDescent::GradientDescent(const LineSearch& line_search, double h)
    : line_search_(line_search), h_(h) {
}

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

        // Считаем норму градиента
        double norm = 0.0;
        for (double val : g) norm += val * val;
        norm = std::sqrt(norm);

        // Формируем единичный вектор направления спуска
        Vector dir(g.size(), 0.0);
        if (norm > 1e-15) {
            for (size_t i = 0; i < g.size(); ++i) {
                dir[i] = -g[i] / norm;
            }
        }

        double step = line_search_.findStep(func, domain, x, dir, f);

        if (step > 0.0) {
            x_prev = x;
            f_prev = f;
            for (size_t i = 0; i < x.size(); ++i) {
                x[i] += step * dir[i];
            }
            x = domain.clip(x);
            f = func.value(x);
        }

        res.history.push_back(x);

        if (crit.stop(iter, f, f_prev, x, x_prev)) {
            res.iters = iter;
            break;
        }
    }

    res.x = x;
    res.f = f;
    return res;
}
