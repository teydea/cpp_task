#include "Domain.h"
#include <cassert>
#include <algorithm>


ClosedRectangle::ClosedRectangle(int n_dim,
    const Vector& lower_bound,
    const Vector& upper_bound)
    : n_dim_(n_dim),
    upper_bound_(upper_bound),
    lower_bound_(lower_bound)
{   
    assert(static_cast<int>(lower_bound_.size()) == n_dim_);
    assert(static_cast<int>(upper_bound_.size()) == n_dim_);

    for (int i = 0; i < n_dim_; ++i) {
        assert(lower_bound_[i] <= upper_bound_[i]);
    }
}

bool ClosedRectangle::contains(const Vector& x) const {
    if (static_cast<int>(x.size()) != n_dim_) return false;
    for (int i = 0; i < n_dim_; ++i) {
        if (x[i] < lower_bound_[i] || x[i] > upper_bound_[i]) {
            return false;
        }
    }
    return true;
}

Vector ClosedRectangle::clip(const Vector& x) const {
    Vector r = x;
    const int m = std::min(n_dim_, static_cast<int>(r.size()));
    for (int i = 0; i < m; ++i) {
        r[i] = std::max(lower_bound_[i], std::min(upper_bound_[i], r[i]));
    }

    return r;
}

Vector ClosedRectangle::sampleUniform(std::mt19937& rng) const {
    Vector v(n_dim_);
    for (int i = 0; i < n_dim_; ++i) {
        std::uniform_real_distribution<double> d(lower_bound_[i], upper_bound_[i]);
        v[i] = d(rng);
    }
    return v;
}

Vector ClosedRectangle::sampleLocal(const Vector& x, double delta, std::mt19937& rng) const {
    Vector v(n_dim_);
    for (int i = 0; i < n_dim_; ++i) {
        double lo = std::max(lower_bound_[i], x[i] - delta);
        double hi = std::min(upper_bound_[i], x[i] + delta);
        if (lo < hi) {
            std::uniform_real_distribution<double> d(lo, hi);
            v[i] = d(rng);
        }
        else v[i] = x[i];
    }
    return v;
}