#pragma once
#include "Optimizer.h"

enum class Objective { Rosenbrock, Sphere, Linear };
enum class Method { Gradient, Random };

struct Settings {
    Objective objective = Objective::Rosenbrock;
    Method method = Method::Gradient;
    Vector start{ 3, -4 }, lower{ -10, -10 }, upper{ 10, 10 }, coefficients{ 1, 1 };
    int iterations = 10000;
    double fTolerance = 0, xTolerance = 0;
    std::vector<std::shared_ptr<StopCriterion>> criteria;

    double maxStep = 0.5, precision = 1e-8, h = 1e-6;
    double probability = 0.5, radius = 1;
    int seed = 42;

    std::unique_ptr<Function> makeFunction() const;
};

OptimizationResult runOptimization(const Settings& settings, const Function& function,
    ProgressHook progress = {}, std::shared_ptr<StopCriterion> cancel = {});
