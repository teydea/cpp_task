#pragma once
#include <string>
#include <vector>

using Vector = std::vector<double>;

struct Snapshot {
    Vector x;
    Vector x_prev;
    double f = 0.0;
    double f_prev = 0.0;
    int iter = 0;
    bool improved = false;
};

class StopCriterion {
public:
    virtual ~StopCriterion() = default;
    virtual bool should_stop(const Snapshot& s) const = 0;
    virtual std::string describe() const = 0;
};

class MaxIterations : public StopCriterion {
    int limit_;
public:
    explicit MaxIterations(int limit);
    bool should_stop(const Snapshot&) const override;
    std::string describe() const override;
};

class FunctionTolerance : public StopCriterion {
    double eps_;
public:
    explicit FunctionTolerance(double eps);
    bool should_stop(const Snapshot&) const override;
    std::string describe() const override;
};

class StepTolerance : public StopCriterion {
    double eps_;
public:
    explicit StepTolerance(double eps);
    bool should_stop(const Snapshot&) const override;
    std::string describe() const override;
};