#include <cstdint>
#include <cstdio>
#include "sieve/seq/sieve_seq.hpp"

static int failures = 0;

static void check(const char* name, std::uint64_t n, std::uint64_t seg,
                  std::uint64_t got, std::uint64_t want) {
    if (got != want) {
        std::printf("FAIL %s: N=%llu seg=%llu got=%llu want=%llu\n", name,
                    (unsigned long long)n, (unsigned long long)seg,
                    (unsigned long long)got, (unsigned long long)want);
        ++failures;
    }
}

int main() {
    // Giá trị pi(N) chuẩn.
    const struct { std::uint64_t n, pi; } known[] = {
        {0, 0}, {1, 0}, {2, 1}, {3, 2}, {4, 2}, {5, 3}, {9, 4}, {10, 4}, {11, 5},
        {25, 9}, {49, 15}, {100, 25}, {1000, 168}, {10000, 1229},
        {100000, 9592}, {1000000, 78498}, {10000000, 664579},
    };
    const std::uint64_t segs[] = {1, 3, 7, 64, 100, 1024, 4097, 32768, 1u << 20};

    for (auto& k : known) {
        check("basic", k.n, 0, sieve_basic(k.n), k.pi);
        for (std::uint64_t s : segs)
            check("segmented", k.n, s, sieve_segmented(k.n, s), k.pi);
    }

    // So khớp S0 và S1 với mọi N nhỏ (biên segment, N chẵn/lẻ, bình phương nguyên tố).
    for (std::uint64_t n = 0; n <= 3000; ++n) {
        std::uint64_t ref = sieve_basic(n);
        for (std::uint64_t s : segs)
            check("seg-vs-basic", n, s, sieve_segmented(n, s), ref);
    }

    if (failures == 0) std::printf("test_sieve: ALL PASSED\n");
    return failures == 0 ? 0 : 1;
}
