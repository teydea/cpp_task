#include "StopCriterion.h"
#include <cmath>
#include <sstream>

MaxIterations::MaxIterations(int limit) : limit_(limit) {}

bool MaxIterations::should_stop(const Snapshot& s) const {
    return s.iter >= limit_;
}

std::string MaxIterations::describe() const {
    std::ostringstream os;
    os << "reached iteration limit (" << limit_ << ")";
    return os.str();
}

FunctionTolerance::FunctionTolerance(double eps) : eps_(eps) {}

bool FunctionTolerance::should_stop(const Snapshot& s) const {
    return s.improved && std::abs(s.f - s.f_prev) < eps_;
}

std::string FunctionTolerance::describe() const {
    std::ostringstream os;
    os << "|delta f| < " << eps_;
    return os.str();
}

StepTolerance::StepTolerance(double eps) : eps_(eps) {}

bool StepTolerance::should_stop(const Snapshot& s) const {
    if (!s.improved) return false;
    double sum = 0.0;
    for (std::size_t i = 0; i < s.x.size(); ++i) {
        double d = s.x[i] - s.x_prev[i];
        sum += d * d;
    }
    return std::sqrt(sum) < eps_;
}

std::string StepTolerance::describe() const {
    std::ostringstream os;
    os << "||delta x|| < " << eps_;
    return os.str();
}