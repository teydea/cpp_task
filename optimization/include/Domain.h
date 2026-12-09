#pragma once
#include <vector>
#include <random>

using Vector = std::vector<double>;

class Domain {
public:
    virtual ~Domain() = default;
    virtual bool contains(const Vector& x) const = 0;
    virtual Vector clip(const Vector& x) const = 0;
    virtual Vector sampleUniform(std::mt19937& rng) const = 0;
    virtual Vector sampleLocal(const Vector& x, double delta,
        std::mt19937& rng) const = 0;
};

class ClosedRectangle : public Domain {
private:
    int n_dim_;
    Vector upper_bound_;
    Vector lower_bound_;
public:
    ClosedRectangle(int n_dim, const Vector& lower_bound, const Vector& upper_bound);
    bool contains(const Vector& x) const override;
    Vector clip(const Vector& x) const override;
    Vector sampleUniform(std::mt19937& rng) const override;
    Vector sampleLocal(const Vector& x, double delta, std::mt19937& rng) const override;

    const Vector& lower() const { return lower_bound_; }
    const Vector& upper() const { return upper_bound_; }
};