#pragma once
#include <cstdint>

// S0: sàng Eratosthenes cơ sở, trả về pi(N) = số nguyên tố <= N.
std::uint64_t sieve_basic(std::uint64_t N);

// S1: sàng phân đoạn tuần tự, segment_bytes là kích thước segment (byte).
std::uint64_t sieve_segmented(std::uint64_t N, std::uint64_t segment_bytes);
