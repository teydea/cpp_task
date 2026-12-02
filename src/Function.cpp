#include "Function.h"

Vector Function::gradient(const Vector& x, double h) const {
    Vector g(dim());
    for (int i = 0; i < dim(); ++i) {
        Vector xp = x, xm = x;
        xp[i] += h;
        xm[i] -= h;
        g[i] = (value(xp) - value(xm)) / (2.0 * h);
    }
    return g;
}