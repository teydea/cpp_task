#pragma once
#include "Optimizer.h"
#include "LineSearch.h"

class GradientDescent : public Optimizer {
private:
    const LineSearch& line_search_;
    double h_;

public:
    GradientDescent(const LineSearch& line_search, double h);

    OptimizationResult optimize(
        const Function& func,
        const Domain& domain,
        const Vector& x0,
        StopCriterion& crit
    ) override;
};
