#pragma once
#include "Optimizer.h"
#include <random>

class RandomSearch : public Optimizer {
private:
    double p_;
    double delta_;
    unsigned seed_;
public:
    explicit RandomSearch(double p = 0.0, double delta = 1.0, unsigned seed = 42);
    OptimizationResult optimize(
        const Function& func,
        const Domain& domain,
        const Vector& x0, 
        StopCriterion& crit
    ) override;
};