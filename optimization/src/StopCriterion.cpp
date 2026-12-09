#include "StopCriterion.h"

MaxIterations::MaxIterations(int n) : max_iter_(n) {}

bool MaxIterations::stop(int, double, double, const Vector&, const Vector&) {
    return ++iter_ >= max_iter_;
}

FunctionTolerance::FunctionTolerance(double eps) : eps_(eps) {}

bool FunctionTolerance::stop(int, double f_cur, double f_prev, const Vector&, const Vector&) {
    return std::abs(f_cur - f_prev) < eps_;
}

StepTolerance::StepTolerance(double eps) : eps_(eps) {}

bool StepTolerance::stop(int, double, double, const Vector& x_cur, const Vector& x_prev) {
    double s = 0;
    for (size_t i = 0; i < x_cur.size(); ++i)
        s += (x_cur[i] - x_prev[i]) * (x_cur[i] - x_prev[i]);
    return std::sqrt(s) < eps_;
}