#include <iostream>
#include <cmath>
#include <iomanip>
#include "TestFunctions.h"
#include "Domain.h"
#include "StopCriterion.h"
#include "GradientDescent.h"

static void print(const char* tag, const OptimizationResult& r) {
    std::cout << std::setw(4) << tag << ": x=(";
    for (size_t i = 0; i < r.x.size(); ++i)
        std::cout << r.x[i] << (i + 1 < r.x.size() ? ", " : "");
    std::cout << "), f=" << r.f << ", iters=" << r.iters << "\n";
}

int main() {
    {
        std::cout << "--- Sphere(2), x0=(3, -4) --- \n";
        //Sphere sphere(2);
        Rosenbrock rb(2);
        ClosedRectangle box(2, { -10.0, -10.0 }, { 10.0, 10.0 });
        Vector x0 = { 3.0, -4.0 };

        MaxIterations crit_gd(10000);
        GradientDescent gd(1.0);
        print("GD", gd.optimize(rb, box, x0, crit_gd));
    }
    
    return 0;
}