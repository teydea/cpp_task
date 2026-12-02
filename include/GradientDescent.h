#pragma once
#include "Optimizer.h"

class GradientDescent : public Optimizer {
private:
    double alpha_;
    double h_;
public:
    explicit GradientDescent(double alpha = 1.0, double h = 1e-6);
    OptimizationResult optimize(const Function& func, const Domain& domain,
        const Vector& x0, StopCriterion& crit) override;
};