#include <cassert>
#include <cmath>
#include "TestFunctions.h"


Polynomial::Polynomial(const Vector& coefs)	: coefs_(coefs), n_dim_(static_cast<int>(coefs.size())) {}

double Polynomial::value(const Vector& x) const {
    assert(n_dim_ == static_cast<int>(x.size()));
    double s = 0.0;
    for (int i = 0; i < n_dim_; ++i) s += coefs_[i] * x[i];
    return s;
}

int Polynomial::dim() const { return n_dim_; }

Rosenbrock::Rosenbrock(int n_dim) : n_dim_(n_dim) {}

double Rosenbrock::value(const Vector& x) const {
    assert(n_dim_ == static_cast<int>(x.size()));
    double s = 0.0;
    for (int i = 0; i + 1 < n_dim_; ++i) {
        double a = x[i + 1] - x[i] * x[i];
        double b = 1.0 - x[i];
        s += 100.0 * a * a + b * b;
    }
    return s;
}

int Rosenbrock::dim() const { return n_dim_; }

Sphere::Sphere(int n_dim) : n_dim_(n_dim) {}

double Sphere::value(const Vector& x) const {
    assert(n_dim_ == static_cast<int>(x.size()));
    double s = 0.0;
    for (int i = 0; i < n_dim_; ++i) s += x[i] * x[i];
    return s;
}

int Sphere::dim() const { return n_dim_; }