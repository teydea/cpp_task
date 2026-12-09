#pragma once
#include "Optimizer.h"
#include <random>

class RandomSearch : public Optimizer {
private:
    std::mt19937& rng_;
    double p_;
    double delta_;
public:
    RandomSearch(std::mt19937& rng, double p = 0.5, double delta = 1.0)
        : rng_(rng), p_(p), delta_(delta) {}
    OptimizationResult optimize(
        const Function& func,
        const Domain& domain,
        const Vector& x0,
        const std::vector<std::shared_ptr<StopCriterion>>& rules,
        ProgressHook hook = nullptr
    ) override;
};