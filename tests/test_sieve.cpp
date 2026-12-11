#include <cstdint>
#include <cstdio>
#include <string>
#include "sieve/seq/sieve_seq.hpp"
#include "sieve/par/sieve_par.hpp"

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

static void check_par(const char* name, std::uint64_t n, std::uint64_t seg,
                      int threads, std::uint64_t got, std::uint64_t want) {
    if (got != want) {
        std::printf("FAIL %s: N=%llu seg=%llu threads=%d got=%llu want=%llu\n", name,
                    (unsigned long long)n, (unsigned long long)seg, threads,
                    (unsigned long long)got, (unsigned long long)want);
        ++failures;
    }
}

static void test_doc_lich() {
    const struct { const char* s; KieuLich kieu; int chunk; } hop_le[] = {
        {"static", KieuLich::Static, 0},
        {"static,4", KieuLich::Static, 4},
        {"dynamic", KieuLich::Dynamic, 0},
        {"dynamic,8", KieuLich::Dynamic, 8},
        {"guided", KieuLich::Guided, 0},
        {"guided,2", KieuLich::Guided, 2},
    };
    for (auto& c : hop_le) {
        LichOmp lich;
        if (!doc_lich(c.s, lich) || lich.kieu != c.kieu || lich.chunk != c.chunk ||
            mo_ta_lich(lich) != c.s) {
            std::printf("FAIL doc_lich valid: %s\n", c.s);
            ++failures;
        }
    }

    const char* khong_hop_le[] = {
        "", "abc", "static,", "dynamic,-1", "guided,abc", "dynamic,1,2",
    };
    for (const char* s : khong_hop_le) {
        LichOmp lich;
        if (doc_lich(s, lich)) {
            std::printf("FAIL doc_lich invalid accepted: %s\n", s);
            ++failures;
        }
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
        check("basic", k.n, 0, sang_co_ban(k.n), k.pi);
        for (std::uint64_t s : segs)
            check("segmented", k.n, s, sang_phan_doan(k.n, s), k.pi);
    }

    // So khớp S0 và S1 với mọi N nhỏ (biên segment, N chẵn/lẻ, bình phương nguyên tố).
    for (std::uint64_t n = 0; n <= 3000; ++n) {
        std::uint64_t ref = sang_co_ban(n);
        for (std::uint64_t s : segs)
            check("seg-vs-basic", n, s, sang_phan_doan(n, s), ref);
    }

    // Kiểm thử đọc/mô tả lịch OpenMP.
    test_doc_lich();

    const int threads_list[] = {1, 2, 4, 8};
    const LichOmp lich_list[] = {
        {KieuLich::Static, 0},
        {KieuLich::Static, 4},
        {KieuLich::Dynamic, 0},
        {KieuLich::Dynamic, 4},
        {KieuLich::Guided, 0},
        {KieuLich::Guided, 2},
    };
    const std::uint64_t large_segs[] = {1024, 4097, 32768, 1u << 20};

    // P1 vs giá trị pi(N) chuẩn với nhiều số thread.
    for (auto& k : known) {
        for (int t : threads_list) {
            check_par("p1", k.n, 0, t, sang_co_ban_song_song(k.n, t), k.pi);
        }
    }

    // P2/P3 vs giá trị pi(N) chuẩn với nhiều số thread, segment và schedule.
    for (auto& k : known) {
        const std::uint64_t* seg_ptr = (k.n <= 10000) ? segs : large_segs;
        const std::size_t seg_cnt = (k.n <= 10000)
                                        ? (sizeof(segs) / sizeof(segs[0]))
                                        : (sizeof(large_segs) / sizeof(large_segs[0]));
        for (int t : threads_list) {
            for (const LichOmp& lich : lich_list) {
                std::string label = "par-" + mo_ta_lich(lich);
                for (std::size_t i = 0; i < seg_cnt; ++i) {
                    check_par(label.c_str(), k.n, seg_ptr[i], t,
                              sang_phan_doan_song_song(k.n, seg_ptr[i], t, lich), k.pi);
                }
            }
        }
    }

    // So khớp trực tiếp P1, P2, P3 với sieve_seq (N = 0..200, gồm N < threads).
    const std::uint64_t small_segs[] = {1, 7, 64};
    const LichOmp cmp_lich[] = {
        {KieuLich::Static, 0},
        {KieuLich::Dynamic, 4},
        {KieuLich::Guided, 2},
    };
    for (std::uint64_t n = 0; n <= 200; ++n) {
        std::uint64_t ref = sang_co_ban(n);
        check_par("p1-vs-seq", n, 0, 4, sang_co_ban_song_song(n, 4), ref);
        for (std::uint64_t s : small_segs) {
            for (const LichOmp& lich : cmp_lich) {
                std::string label = "par-vs-seq-" + mo_ta_lich(lich);
                check_par(label.c_str(), n, s, 4,
                          sang_phan_doan_song_song(n, s, 4, lich), ref);
            }
        }
    }

    // Chạy lặp nhiều lần với nhiều số thread để rà race condition (N = 10^6, pi = 78498).
    const std::uint64_t n_race = 1000000;
    const std::uint64_t want_race = 78498;
    const int race_threads[] = {2, 4, 8};
    const std::uint64_t race_segs[] = {4097, 32768};
    const LichOmp race_lich[] = {
        {KieuLich::Static, 0},
        {KieuLich::Dynamic, 4},
        {KieuLich::Guided, 2},
    };
    for (int rep = 0; rep < 10; ++rep) {
        for (int t : race_threads) {
            check_par("race-p1", n_race, 0, t, sang_co_ban_song_song(n_race, t), want_race);
            for (std::uint64_t s : race_segs) {
                for (const LichOmp& lich : race_lich) {
                    std::string label = "race-" + mo_ta_lich(lich);
                    check_par(label.c_str(), n_race, s, t,
                              sang_phan_doan_song_song(n_race, s, t, lich), want_race);
                }
            }
        }
    }

    if (failures == 0) std::printf("test_sieve: ALL PASSED\n");
    return failures == 0 ? 0 : 1;
}
