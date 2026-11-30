#include <cstdio>
#include <vector>
#ifdef _OPENMP
#include <omp.h>
#endif
#include "common/args.hpp"
#include "common/timer.hpp"

int main(int argc, char** argv) {
    Args a = parse_args(argc, argv);
#ifdef _OPENMP
    omp_set_num_threads(a.threads);
#endif
    Timer t;
    std::vector<double> x(a.n, 1.0), y(a.n, 2.0);
    double t_init = t.seconds();
    std::printf("dot_bench skeleton: algo=%s n=%llu threads=%d runs=%d t_init=%.6f s\n",
                a.algo.c_str(), (unsigned long long)a.n, a.threads, a.runs, t_init);
    // TODO: gọi dot_seq / các bản song song, đo t_compute, in CSV.
    return 0;
}
