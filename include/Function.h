#pragma once
#include <cmath>
#include <vector>

using Vector = std::vector<double>;

class Function {
public:
	virtual ~Function() = default;
	virtual double value(const Vector& x) const = 0;
	virtual int dim() const = 0;
	virtual Vector gradient(const Vector& x, double h = 1e-6) const;
};