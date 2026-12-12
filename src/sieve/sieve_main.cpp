#include <cstdint>
#include <cstdio>
#include <string>
#ifdef _OPENMP
#include <omp.h>
#endif
#include "common/args.hpp"
#include "common/timer.hpp"
#include "sieve/seq/sieve_seq.hpp"
#include "sieve/par/sieve_par.hpp"

// Chạy đúng thuật toán theo a.algo, trả về count = pi(N) và tách t_init, t_compute.
// Trả về false nếu tên thuật toán không hợp lệ.
static bool chay_thuat_toan(const Args& a, const LichOmp& lich,
                            std::uint64_t& count, double& t_init, double& t_compute) {
    const std::string& algo = a.algo;
    if (algo == "s0" || algo == "basic") {
        count = sang_co_ban(a.n, &t_init, &t_compute);
    } else if (algo == "s1" || algo == "seq" || algo == "segmented") {
        count = sang_phan_doan(a.n, a.segment, &t_init, &t_compute);
    } else if (algo == "p1") {
        count = sang_co_ban_song_song(a.n, a.threads, &t_init, &t_compute);
    } else if (algo == "p2" || algo == "p3" || algo == "par") {
        count = sang_phan_doan_song_song(a.n, a.segment, a.threads, lich, &t_init, &t_compute);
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

    const std::string& algo = a.algo;
    const bool la_co_ban = (algo == "s0" || algo == "basic" || algo == "p1");
    const bool la_tuan_tu = (algo == "s0" || algo == "basic" || algo == "s1" ||
                             algo == "seq" || algo == "segmented");
    const bool la_phan_doan_song_song = (algo == "p2" || algo == "p3" || algo == "par");

    if (!(la_co_ban || la_tuan_tu || la_phan_doan_song_song)) {
        std::fprintf(stderr, "Loi: --algo '%s' khong hop le "
                             "(dung s0|basic, s1|seq|segmented, p1, p2, p3|par)\n",
                     a.algo.c_str());
        return 1;
    }

    std::string ten_lich = la_phan_doan_song_song ? mo_ta_lich(lich) : "-";
    for (char& c : ten_lich)
        if (c == ',') c = ':';  // "dynamic,8" -> "dynamic:8" để không làm lệch cột CSV

    const unsigned long long cot_segment = la_co_ban ? 0ULL : (unsigned long long)a.segment;
    int cot_threads = 1;
    if (!la_tuan_tu) {
#ifdef _OPENMP
        cot_threads = (a.threads > 0) ? a.threads : omp_get_max_threads();
#else
        cot_threads = (a.threads > 0) ? a.threads : 1;
#endif
    }

    const int so_lan = a.runs > 0 ? a.runs : 1;

    // 1 lần warm-up không tính vào kết quả (khởi tạo thread pool OpenMP, làm nóng cache).
    std::uint64_t warmup_count = 0;
    double warmup_init = 0.0, warmup_compute = 0.0;
    chay_thuat_toan(a, lich, warmup_count, warmup_init, warmup_compute);
    volatile std::uint64_t giu_warmup = warmup_count;
    (void)giu_warmup;

    // Một dòng CSV cho mỗi lần chạy (đơn vị thời gian: giây).
    std::printf("algo,N,segment,schedule,threads,run,t_init,t_compute,t_total,count\n");
    for (int lan = 1; lan <= so_lan; ++lan) {
        std::uint64_t count = 0;
        double t_init = 0.0, t_compute = 0.0;
        Timer dong_ho_tong;
        chay_thuat_toan(a, lich, count, t_init, t_compute);
        const double t_total = dong_ho_tong.seconds();

        if (count != warmup_count) {
            std::fprintf(stderr, "Loi: ket qua khong nhat quan giua cac lan chay "
                                 "(warmup=%llu, run %d=%llu)\n",
                         (unsigned long long)warmup_count, lan, (unsigned long long)count);
            return 1;
        }

        std::printf("%s,%llu,%llu,%s,%d,%d,%.6f,%.6f,%.6f,%llu\n",
                    a.algo.c_str(), (unsigned long long)a.n, cot_segment,
                    ten_lich.c_str(), cot_threads, lan,
                    t_init, t_compute, t_total, (unsigned long long)count);
    }
    return 0;
}