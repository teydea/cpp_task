#include "LineSearch.h"

FibonacciLineSearch::FibonacciLineSearch(double max_step, double eps)
    : max_step_(max_step), eps_(eps) {
}

double  FibonacciLineSearch::fib(int n) {
    double  a = 1.0, b = 1.0;
    for (int i = 2; i <= n; ++i) {
        double  next = a + b;
        a = b;
        b = next;
    }
    return b;
}

double FibonacciLineSearch::findStep(
    const Function& func,
    const Domain& domain,
    const Vector& x,
    const Vector& dir,
    double f_curr
) const
{
    int N = 1;
    while (fib(N) < max_step_ / eps_) {
        N++;
    }

    auto eval = [&](double step) {
        Vector x_try = x;
        for (size_t i = 0; i < x.size(); ++i) {
            x_try[i] += step * dir[i];
        }
        return func.value(domain.clip(x_try));
    };

    double a = 0.0;
    double b = max_step_;

    double x1 = a + (fib(N - 2) / fib(N)) * (b - a);
    double x2 = a + (fib(N - 1) / fib(N)) * (b - a);
    double f1 = eval(x1);
    double f2 = eval(x2);

    for (int k = 1; k < N - 1; ++k) {
        if (f1 < f2) {
            b = x2;
            x2 = x1;
            f2 = f1;
            x1 = a + (fib(N - k - 2) / fib(N - k)) * (b - a);
            f1 = eval(x1);
        }
        else {
            a = x1;
            x1 = x2;
            f1 = f2;
            x2 = a + (fib(N - k - 1) / fib(N - k)) * (b - a);
            f2 = eval(x2);
        }
    }

    double best_step = (a + b) * 0.5;
    return (eval(best_step) < f_curr) ? best_step : 0.0;
}
