#pragma once
#include "Function.h"
#include "Domain.h"
#include <vector>

class LineSearch {
public:
    virtual ~LineSearch() = default;

    virtual double findStep(
        const Function& func,
        const Domain& domain,
        const Vector& x,
        const Vector& dir,
        double f_curr
    ) const = 0;
};


class FibonacciLineSearch : public LineSearch {
private:
    double max_step_;
    double eps_;

    static double fib(int n);

public:
public:
    FibonacciLineSearch(double max_step = 1.0, double eps = 1e-6);

    double findStep(
        const Function& func,
        const Domain& domain,
        const Vector& x,
        const Vector& dir,
        double f_curr
    ) const override;
};