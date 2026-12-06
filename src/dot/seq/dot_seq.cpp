#include "dot/seq/dot_seq.hpp"

double dot_seq(const double* a, const double* b, std::size_t n) {
    double sum = 0;
    for (std::size_t i = 0; i < n; i ++){
        sum += a[i] * b[i];
    }
    return sum;
}
