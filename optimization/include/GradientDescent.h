#pragma once
#include "Optimizer.h"
#include "LineSearch.h"

class GradientDescent : public Optimizer {
private:
    const LineSearch& line_search_;
    double h_;

public:
    GradientDescent(const LineSearch& ls, double h)
        : line_search_(ls), h_(h) {}
    OptimizationResult optimize(
        const Function& func,
        const Domain& domain,
        const Vector& x0,
        const std::vector<std::shared_ptr<StopCriterion>>& rules,
        ProgressHook hook = nullptr
    ) override;
};