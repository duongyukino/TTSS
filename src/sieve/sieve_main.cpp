#include <cstdio>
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
    std::printf("sieve_bench skeleton: algo=%s N=%llu segment=%llu schedule=%s threads=%d runs=%d\n",
                a.algo.c_str(), (unsigned long long)a.n, (unsigned long long)a.segment,
                a.schedule.c_str(), a.threads, a.runs);
    // TODO: gọi sieve_basic / sieve_segmented / các bản song song, đo t_init, t_compute, in CSV.
    return 0;
}
