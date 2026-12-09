#pragma once
#include "Function.h"
#include "Domain.h"
#include "StopCriterion.h"
#include <functional>
#include <memory>

struct OptimizationResult {
    Vector x;
    double f = 0.0;
    int iters = 0;
    std::string reason;
    std::vector<Vector> history;
};

using ProgressHook = std::function<void(const Snapshot&)>;

class Optimizer {
public:
    virtual ~Optimizer() = default;

    virtual OptimizationResult optimize(
        const Function& func,
        const Domain& domain,
        const Vector& x0,
        const std::vector<std::shared_ptr<StopCriterion>>& rules,
        ProgressHook hook = nullptr
    ) = 0;
};