#include "sieve/seq/sieve_seq.hpp"
#include <algorithm>
#include <cmath>
#include <vector>

// Sàng các số nguyên tố <= limit (dùng cho số nguyên tố cơ sở).
static std::vector<std::uint32_t> small_primes(std::uint64_t limit) {
    std::vector<std::uint32_t> primes;
    if (limit < 2) return primes;
    std::vector<unsigned char> comp(limit + 1, 0);
    for (std::uint64_t i = 2; i <= limit; ++i) {
        if (!comp[i]) {
            primes.push_back(static_cast<std::uint32_t>(i));
            for (std::uint64_t j = i * i; j <= limit; j += i) comp[j] = 1;
        }
    }
    return primes;
}

// S0: sàng Eratosthenes cơ sở, mảng byte [0..N].
std::uint64_t sieve_basic(std::uint64_t N) {
    if (N < 2) return 0;
    std::vector<unsigned char> comp(N + 1, 0);
    std::uint64_t count = 0;
    for (std::uint64_t i = 2; i <= N; ++i) {
        if (!comp[i]) {
            ++count;
            for (std::uint64_t j = i * i; j <= N; j += i) comp[j] = 1;
        }
    }
    return count;
}

// S1: sàng phân đoạn, chỉ lưu số lẻ. Chỉ số idx ứng với số lẻ 2*idx+1.
std::uint64_t sieve_segmented(std::uint64_t N, std::uint64_t segment_bytes) {
    if (N < 2) return 0;
    std::uint64_t count = 1;               // số nguyên tố 2
    if (N < 3) return count;

    std::uint64_t sq = static_cast<std::uint64_t>(std::sqrt(static_cast<long double>(N)));
    while (sq * sq > N) --sq;
    while ((sq + 1) * (sq + 1) <= N) ++sq;
    std::vector<std::uint32_t> primes = small_primes(sq);   // gồm cả 2, bỏ qua khi sàng lẻ

    const std::uint64_t seg = std::max<std::uint64_t>(segment_bytes, 1);
    const std::uint64_t last_idx = (N - 1) / 2;             // idx lớn nhất, số 2*idx+1 <= N
    std::vector<unsigned char> block(seg);

    for (std::uint64_t lo = 1; lo <= last_idx; lo += seg) {
        std::uint64_t hi = std::min(lo + seg - 1, last_idx);
        std::uint64_t len = hi - lo + 1;
        std::fill(block.begin(), block.begin() + len, 0);

        for (std::uint32_t p : primes) {
            if (p == 2) continue;
            std::uint64_t pp = static_cast<std::uint64_t>(p) * p;
            if (pp > 2 * hi + 1) break;
            std::uint64_t first = (pp - 1) / 2;             // chỉ số của p*p
            std::uint64_t start;
            if (first >= lo) {
                start = first;
            } else {
                std::uint64_t r = (lo - first) % p;         // bước nhảy giữa các bội lẻ là p
                start = (r == 0) ? lo : lo + (p - r);
            }
            for (std::uint64_t j = start; j <= hi; j += p) block[j - lo] = 1;
        }
        for (std::uint64_t k = 0; k < len; ++k) count += (block[k] == 0);
    }
    return count;
}
