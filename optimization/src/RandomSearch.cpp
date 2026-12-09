#include "RandomSearch.h"

RandomSearch::RandomSearch(double p, double delta, unsigned seed)
    : p_(p), delta_(delta), seed_(seed) {
}

OptimizationResult RandomSearch::optimize(
    const Function& func, 
    const Domain& domain,
    const Vector& x0, StopCriterion& crit
)
{
    std::mt19937 rng(seed_);
    std::uniform_real_distribution<double> unif(0.0, 1.0);

    OptimizationResult res;
    Vector x = domain.clip(x0);
    double f = func.value(x);
    res.history.push_back(x);

    Vector x_prev = x;
    double f_prev = f;

    for (int iter = 1; ; ++iter) {
        Vector y = (unif(rng) < p_)
            ? domain.sampleLocal(x, delta_, rng)
            : domain.sampleUniform(rng);

        double fy = func.value(y);
        if (fy < f) {
            x_prev = x; f_prev = f;
            x = y; f = fy;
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