#pragma once
#include <vector>
#include <functional>
#include <cmath>

using Vector = std::vector<double>;


class StopCriterion {
public:
    virtual  ~StopCriterion() = default;
    virtual bool stop(int iter, double f_cur, double f_prev,
        const Vector& x_cur, const Vector& x_prev) = 0;
};

class MaxIterations : public StopCriterion {
private:
    int max_iter_, iter_ = 0;
public:
    explicit MaxIterations(int n);
    bool stop(int, double, double, const Vector&, const Vector&) override;
};

class FunctionTolerance : public StopCriterion {
    double eps_;
public:
    explicit FunctionTolerance(double eps);
    bool stop(int, double f_cur, double f_prev, const Vector&, const Vector&) override;
};

class StepTolerance : public StopCriterion {
    double eps_;
public:
    explicit StepTolerance(double eps);
    bool stop(int, double, double, const Vector& x_cur, const Vector& x_prev) override;
};