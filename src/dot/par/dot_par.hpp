#pragma once
#include <cstddef>

enum class KieuLichDot { Static, Dynamic };

// D1: parallel for + reduction(+:sum).
double dot_d1(const double* a, const double* b, std::size_t n, int threads);

// D2: tổng riêng mỗi thread partial[t], cộng lại ở cuối.
//   padding = false: các partial nằm sát nhau (8 byte/ô)  -> false sharing.
//   padding = true : mỗi partial chiếm riêng 1 cache line (64 byte).
double dot_d2(const double* a, const double* b, std::size_t n, int threads, bool padding);

// D3: D1 với schedule(static/dynamic, chunk) và tùy chọn simd.
//   chunk = 0: dùng chunk mặc định của OpenMP.
double dot_d3(const double* a, const double* b, std::size_t n, int threads,
              KieuLichDot kieu, int chunk, bool simd);
