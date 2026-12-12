#pragma once
#include <cstdint>

// S0: sàng Eratosthenes cơ sở, trả về pi(N) = số nguyên tố <= N.
std::uint64_t sang_co_ban(std::uint64_t N,
                          double* t_init = nullptr,
                          double* t_compute = nullptr);

// S1: sàng phân đoạn tuần tự, byte_moi_doan là kích thước segment (byte).
std::uint64_t sang_phan_doan(std::uint64_t N, std::uint64_t byte_moi_doan,
                             double* t_init = nullptr,
                             double* t_compute = nullptr);
