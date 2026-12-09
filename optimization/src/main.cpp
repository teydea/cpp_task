#include <iostream>
#include <cmath>
#include <iomanip>
#include "TestFunctions.h"
#include "Domain.h"
#include "StopCriterion.h"
#include "LineSearch.h"
#include "GradientDescent.h"

const double EPS = 1e-8;

static void print(const char* tag, const OptimizationResult& r) {
    std::cout << std::setw(4) << tag << ": x=(";
    for (size_t i = 0; i < r.x.size(); ++i)
        std::cout << r.x[i] << (i + 1 < r.x.size() ? ", " : "");
    std::cout << "), f=" << r.f << ", iters=" << r.iters << "\n";
}

int main() {
    {
        std::cout << "--- Rosenbrock(2), x0=(3, -4) --- \n";
        Rosenbrock rb(2);
        ClosedRectangle box(2, { -10.0, -10.0 }, { 10.0, 10.0 });
        Vector x0 = { 3.0, -4.0 };
        FibonacciLineSearch fib(0.5, EPS);
        MaxIterations crit(10000);

        GradientDescent gd(fib, 1e-6);
        print("GD", gd.optimize(rb, box, x0, crit));
    }
    
    return 0;
}