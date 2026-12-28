#include "dot/par/dot_par.hpp"
#include <cstdint>
#include <omp.h>
#include <vector>

// ---------------------------------------------------------------- D1
double dot_d1(const double* a, const double* b, std::size_t n, int threads) {
    double tong = 0.0;
    const std::int64_t N = static_cast<std::int64_t>(n);
#pragma omp parallel for num_threads(threads) reduction(+ : tong)
    for (std::int64_t i = 0; i < N; ++i) tong += a[i] * b[i];
    return tong;
}

// ---------------------------------------------------------------- D2
namespace {

// Độ rộng cache line: x86 là 64 byte, Apple Silicon (M1/M2/M3) là 128 byte.
// Dùng 128 để padding đủ cho cả hai loại máy.
constexpr std::size_t kCacheLine = 128;

struct OKhongDem { double v = 0.0; };                       // 8 byte: nhiều ô chung 1 cache line
struct alignas(kCacheLine) OCoDem { double v = 0.0; };      // mỗi ô một cache line riêng

template <class O>
double dot_partial(const double* a, const double* b, std::size_t n, int threads) {
    std::vector<O> partial(static_cast<std::size_t>(threads));  // value-init => 0
#pragma omp parallel num_threads(threads)
    {
        const std::size_t t  = static_cast<std::size_t>(omp_get_thread_num());
        const std::size_t nt = static_cast<std::size_t>(omp_get_num_threads());
        // Chia khối liền nhau; đúng với cả n < nt (khối rỗng).
        const std::size_t lo = n * t / nt;
        const std::size_t hi = n * (t + 1) / nt;
        // Dùng con trỏ volatile để compiler PHẢI đọc/ghi bộ nhớ ở mỗi vòng lặp.
        // Nếu không, -O3 sẽ giữ tổng trong thanh ghi, ghi 1 lần ở cuối
        // và false sharing biến mất (d2 sẽ nhanh bằng d2pad).
        volatile double* o = &partial[t].v;
        for (std::size_t i = lo; i < hi; ++i) *o = *o + a[i] * b[i];
    }
    double tong = 0.0;
    for (const O& o : partial) tong += o.v;   // ô thread không dùng vẫn = 0
    return tong;
}

}  // namespace

double dot_d2(const double* a, const double* b, std::size_t n, int threads, bool padding) {
    return padding ? dot_partial<OCoDem>(a, b, n, threads)
                   : dot_partial<OKhongDem>(a, b, n, threads);
}

// ---------------------------------------------------------------- D3
double dot_d3(const double* a, const double* b, std::size_t n, int threads,
              KieuLichDot kieu, int chunk, bool simd) {
    omp_set_schedule(kieu == KieuLichDot::Static ? omp_sched_static : omp_sched_dynamic,
                     chunk);
    double tong = 0.0;
    const std::int64_t N = static_cast<std::int64_t>(n);
    if (simd) {
#pragma omp parallel for simd num_threads(threads) schedule(runtime) reduction(+ : tong)
        for (std::int64_t i = 0; i < N; ++i) tong += a[i] * b[i];
    } else {
#pragma omp parallel for num_threads(threads) schedule(runtime) reduction(+ : tong)
        for (std::int64_t i = 0; i < N; ++i) tong += a[i] * b[i];
    }
    return tong;
}