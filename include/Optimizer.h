#pragma once
#include "Function.h"
#include "Domain.h"
#include "StopCriterion.h"

struct OptimizationResult {
	Vector x;
	double f = 0.0;
	int iters = 0;
	std::vector<Vector> history;
};

class Optimizer {
public:
	virtual ~Optimizer() = default;
	virtual OptimizationResult optimize(
		const Function& func, 
		const Domain& domain, 
		const Vector& x0, 
		StopCriterion& crit
	) = 0;
};