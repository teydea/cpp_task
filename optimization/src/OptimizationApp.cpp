#include "OptimizationApp.h"
#include "GradientDescent.h"
#include "RandomSearch.h"
#include "TestFunctions.h"
#include <cmath>
#include <stdexcept>

std::unique_ptr<Function> Settings::makeFunction() const {
    for (int i = 0; i < 2; ++i) {
        if (!(lower[i] < upper[i]) || !std::isfinite(upper[i] - lower[i]))
            throw std::invalid_argument("Each lower bound must be below its upper bound.");
        if (!(lower[i] <= start[i] && start[i] <= upper[i]))
            throw std::invalid_argument("Start point outside the rectangle.");
    }
    if (iterations < 0 || fTolerance < 0 || xTolerance < 0)
        throw std::invalid_argument(
            "Use a nonnegative iteration limit (0 disables it) and nonnegative tolerances.");
    if (criteria.empty() && iterations == 0 && fTolerance == 0 && xTolerance == 0)
        throw std::invalid_argument("At least one stop criterion must be enabled.");
    if (method == Method::Gradient) {
        if (!(h > 0 && precision > 0 && precision < maxStep && std::isfinite(maxStep / precision)))
            throw std::invalid_argument("Require h > 0 and 0 < precision < max step.");
    }
    else if (probability < 0 || probability > 1 || radius <= 0 || seed < 0) {
        throw std::invalid_argument("Require probability in [0, 1], radius > 0 and seed >= 0.");
    }

    std::unique_ptr<Function> function;
    switch (objective) {
    case Objective::Sphere: function = std::make_unique<Sphere>(); break;
    case Objective::Linear: function = std::make_unique<Polynomial>(coefficients); break;
    default: function = std::make_unique<Rosenbrock>(); break;
    }
    for (double x : {lower[0], upper[0]}) {
        for (double y : {lower[1], upper[1]}) {
            if (!std::isfinite(function->value({ x, y })))
                throw std::invalid_argument("Function overflow. Reduce bounds or coefficients.");
        }
    }
    return function;
}

OptimizationResult runOptimization(const Settings& s, const Function& function,
    ProgressHook progress, std::shared_ptr<StopCriterion> cancel) {
    ClosedRectangle box(2, s.lower, s.upper);

    std::vector<std::shared_ptr<StopCriterion>> rules = s.criteria;
    if (rules.empty()) {
        if (s.iterations > 0) rules.push_back(std::make_shared<MaxIterations>(s.iterations));
        if (s.fTolerance > 0) rules.push_back(std::make_shared<FunctionTolerance>(s.fTolerance));
        if (s.xTolerance > 0) rules.push_back(std::make_shared<StepTolerance>(s.xTolerance));
    }
    if (cancel) rules.push_back(cancel);

    FibonacciLineSearch line(s.maxStep, s.precision);
    std::mt19937 rng(s.seed);
    std::unique_ptr<Optimizer> optimizer;
    if (s.method == Method::Random)
        optimizer = std::make_unique<RandomSearch>(rng, s.probability, s.radius);
    else
        optimizer = std::make_unique<GradientDescent>(line, s.h);

    return optimizer->optimize(function, box, s.start, rules, progress);
}