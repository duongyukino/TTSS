#include <cstdio>
#include <string>
#ifdef _OPENMP
#include <omp.h>
#endif
#include "common/args.hpp"
#include "common/timer.hpp"
#include "sieve/seq/sieve_seq.hpp"
#include "sieve/par/sieve_par.hpp"

// Chạy đúng thuật toán theo a.algo, trả về pi(N).
// Trả về false nếu tên thuật toán hoặc lịch không hợp lệ.
static bool chay_thuat_toan(const Args& a, const LichOmp& lich, std::uint64_t& pi) {
    const std::string& algo = a.algo;
    if (algo == "s0" || algo == "basic") {
        pi = sang_co_ban(a.n);
    } else if (algo == "s1" || algo == "seq") {
        pi = sang_phan_doan(a.n, a.segment);
    } else if (algo == "p1") {
        pi = sang_co_ban_song_song(a.n, a.threads);
    } else if (algo == "p2" || algo == "p3" || algo == "par") {
        pi = sang_phan_doan_song_song(a.n, a.segment, a.threads, lich);
    } else {
        return false;
    }
    return true;
}

int main(int argc, char** argv) {
    Args a = parse_args(argc, argv);
#ifdef _OPENMP
    if (a.threads > 0) omp_set_num_threads(a.threads);
#endif

    // Chọn lịch: p2 luôn là schedule(static); p3/par đọc từ --schedule.
    LichOmp lich;  // mặc định: Static, chunk = 0 (static thường, chia khối liền nhau)
    if (a.algo == "p3" || a.algo == "par") {
        if (!doc_lich(a.schedule, lich)) {
            std::fprintf(stderr, "Loi: --schedule '%s' khong hop le "
                                 "(dung static[,k] | dynamic[,k] | guided[,k])\n",
                         a.schedule.c_str());
            return 1;
        }
    }
    const bool la_phan_doan_song_song = (a.algo == "p2" || a.algo == "p3" || a.algo == "par");
    std::string ten_lich = la_phan_doan_song_song ? mo_ta_lich(lich) : "-";
    for (char& c : ten_lich)
        if (c == ',') c = ':';  // "dynamic,8" -> "dynamic:8" để không làm lệch cột CSV

    // Kiểm tra tên thuật toán trước khi in gì ra.
    const std::string& algo = a.algo;
    if (!(algo == "s0" || algo == "basic" || algo == "s1" || algo == "seq" || algo == "p1" ||
          la_phan_doan_song_song)) {
        std::fprintf(stderr, "Loi: --algo '%s' khong hop le "
                             "(dung s0|basic, s1|seq, p1, p2, p3|par)\n",
                     a.algo.c_str());
        return 1;
    }

    const int so_lan = a.runs > 0 ? a.runs : 1;

    // Một dòng CSV cho mỗi lần chạy, để script phía sau tính median / IQR.
    std::printf("algo,N,segment,schedule,threads,run,pi,time_ms\n");
    for (int lan = 1; lan <= so_lan; ++lan) {
        std::uint64_t pi = 0;
        Timer dong_ho;                 // bắt đầu đo ngay khi tạo
        chay_thuat_toan(a, lich, pi);  // tên algo đã được kiểm tra ở trên
        const double ms = dong_ho.seconds() * 1000.0;
        std::printf("%s,%llu,%llu,%s,%d,%d,%llu,%.3f\n",
                    a.algo.c_str(), (unsigned long long)a.n, (unsigned long long)a.segment,
                    ten_lich.c_str(), a.threads, lan, (unsigned long long)pi, ms);
    }
    return 0;
}