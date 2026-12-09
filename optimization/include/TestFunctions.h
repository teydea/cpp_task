#pragma once
#include "Function.h"

class Polynomial : public Function {
private:
	Vector coefs_;
	int n_dim_;
public:
	explicit Polynomial(const Vector& coefs);
	double value(const Vector& x) const override;
	int dim() const override;
};

class Rosenbrock : public Function {
private:
    int n_dim_;
public:
    explicit Rosenbrock(int n_dim = 2);
    double value(const Vector& x) const override;
    int dim() const override;
};

class Sphere : public Function {
private:
	int n_dim_;
public:
	explicit Sphere(int n_dim = 2);
	double value(const Vector& x) const override;
	int dim() const override;
};