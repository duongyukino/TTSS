
#include "sieve/par/sieve_par.hpp"
#include "common/timer.hpp"
#include <omp.h>
#include <algorithm>
#include <cmath>
#include <cstring>
#include <memory>
#include <vector>
 
using namespace std;

// Sàng các số nguyên tố <= gioi_han (dùng cho số nguyên tố cơ sở)
// sqrt(N) nhỏ nên dùng tuần tự
static vector<uint32_t> sang_so_nguyen_to_co_so(uint64_t gioi_han) {
    vector<uint32_t> cac_so_nt;
    if (gioi_han < 2) return cac_so_nt;
    vector<unsigned char> la_hop_so(gioi_han + 1, 0);
    for (uint64_t i = 2; i <= gioi_han; ++i) {
        if (!la_hop_so[i]) {
            cac_so_nt.push_back(static_cast<uint32_t>(i));
            for (uint64_t j = i * i; j <= gioi_han; j += i) la_hop_so[j] = 1;
        }
    }
    return cac_so_nt;
}

// Tính căn bậc hai
static uint64_t can_bac_hai_nguyen(uint64_t N) {
    uint64_t r = static_cast<uint64_t>(sqrt(static_cast<long double>(N)));
    while (r * r > N) --r;
    while ((r + 1) * (r + 1) <= N) ++r;
    return r;
}

static int chon_so_thread(int so_luong_thread) {
    return so_luong_thread > 0 ? so_luong_thread : omp_get_max_threads();
}

bool doc_lich(const string& s, LichOmp& ket_qua) {
    string ten = s;
    int chunk = 0;
    size_t dau_phay = s.find(',');
    if (dau_phay != string::npos) {
        ten = s.substr(0, dau_phay);
        string phan_chunk = s.substr(dau_phay + 1);
        if (phan_chunk.empty()) return false;
        for (char c : phan_chunk)
            if (c < '0' || c > '9') return false;
        chunk = stoi(phan_chunk);
    }
    if (ten == "static")       ket_qua.kieu = KieuLich::Static;
    else if (ten == "dynamic") ket_qua.kieu = KieuLich::Dynamic;
    else if (ten == "guided")  ket_qua.kieu = KieuLich::Guided;
    else return false;
    ket_qua.chunk = chunk;
    return true;
}

string mo_ta_lich(LichOmp lich) {
    string ten = (lich.kieu == KieuLich::Static)  ? "static"
               : (lich.kieu == KieuLich::Dynamic) ? "dynamic"
                                                   : "guided";
    if (lich.chunk > 0) ten += "," + to_string(lich.chunk);
    return ten;
}

// P1: sàng cơ sở song song, chia mảng [2, ..., N] thành các khối liền nhau
uint64_t sang_co_ban_song_song(uint64_t N, int so_luong_thread,
                               double* t_init, double* t_compute) {
    if (N < 2) {
        if (t_init) *t_init = 0.0;
        if (t_compute) *t_compute = 0.0;
        return 0;
    }

    Timer dong_ho;
    const uint64_t can_n = can_bac_hai_nguyen(N);
    const vector<uint32_t> cac_so_nt = sang_so_nguyen_to_co_so(can_n);

    unique_ptr<unsigned char[]> la_hop_so(new unsigned char[N + 1]);
    unsigned char* const mang = la_hop_so.get();

    const uint64_t tong = N - 1;  // số phần tử trong [2, ..., N]
    const double init_s = dong_ho.seconds();

    dong_ho.reset();
    uint64_t dem = 0;

     #pragma omp parallel num_threads(chon_so_thread(so_luong_thread)) reduction(+:dem)
    {
        const uint64_t so_thread = static_cast<uint64_t>(omp_get_num_threads());
        const uint64_t id = static_cast<uint64_t>(omp_get_thread_num());

        // Khối [thap, cao] của thread này; các khối rời nhau và phủ kín [2,..., N].
        const uint64_t thap = 2 + tong * id / so_thread;
        const uint64_t cao = 2 + tong * (id + 1) / so_thread; 
        if (thap < cao) {
            memset(mang + thap, 0, cao - thap);

            for (uint32_t p32 : cac_so_nt) {
                const uint64_t p = p32;
                const uint64_t p_binh_phuong = p * p;
                if (p_binh_phuong >= cao) break;
                // Bội đầu tiên của p trong khối, nhưng không nhỏ hơn p*p.
                uint64_t bat_dau = ((thap + p - 1) / p) * p;
                if (bat_dau < p_binh_phuong) bat_dau = p_binh_phuong;
                for (uint64_t j = bat_dau; j < cao; j += p) mang[j] = 1;
            }

            // Chỉ đọc khối của chính mình -> không cần đồng bộ.
            uint64_t dem_rieng = 0;
            for (uint64_t i = thap; i < cao; ++i) dem_rieng += (mang[i] == 0);
            dem += dem_rieng;
        }
    }
    const double comp_s = dong_ho.seconds();
    if (t_init) *t_init = init_s;
    if (t_compute) *t_compute = comp_s;
    return dem;
}

// P2/P3: sàng phân đoạn song song (chỉ số lẻ, idx <-> 2*idx+1, giống S1)
static uint64_t sang_mot_doan(uint64_t thap, uint64_t cao,
                              const vector<uint32_t>& cac_so_nt,
                              unsigned char* khoi) {
    const uint64_t do_dai = cao - thap + 1;
    memset(khoi, 0, do_dai);

    for (uint32_t p32 : cac_so_nt) {
        const uint64_t p = p32;
        if (p == 2) continue;
        const uint64_t p_binh_phuong = p * p;
        if (p_binh_phuong > 2 * cao + 1) break;
        const uint64_t chi_so_dau = (p_binh_phuong - 1) / 2;  // chỉ số của p*p
        uint64_t bat_dau;
        if (chi_so_dau >= thap) {
            bat_dau = chi_so_dau;
        } else {
            const uint64_t du = (thap - chi_so_dau) % p;      // bước giữa các bội lẻ là p
            bat_dau = (du == 0) ? thap : thap + (p - du);
        }
        for (uint64_t j = bat_dau; j <= cao; j += p) khoi[j - thap] = 1;
    }

    uint64_t dem = 0;
    for (uint64_t k = 0; k < do_dai; ++k) dem += (khoi[k] == 0);
    return dem;
}

uint64_t sang_phan_doan_song_song(uint64_t N, uint64_t byte_moi_doan,
                                  int so_luong_thread, LichOmp lich,
                                  double* t_init, double* t_compute) {
    if (N < 2) {
        if (t_init) *t_init = 0.0;
        if (t_compute) *t_compute = 0.0;
        return 0;
    }
    if (N < 3) {
        if (t_init) *t_init = 0.0;
        if (t_compute) *t_compute = 0.0;
        return 1;  // chỉ có số 2
    }

    Timer dong_ho;
    const uint64_t can_n = can_bac_hai_nguyen(N);
    const vector<uint32_t> cac_so_nt = sang_so_nguyen_to_co_so(can_n);  // chỉ đọc trong vùng song song

    const uint64_t kich_thuoc_doan = max<uint64_t>(byte_moi_doan, 1);
    const uint64_t chi_so_cuoi = (N - 1) / 2;                 // idx lớn nhất, 2*idx+1 <= N
    // Các chỉ số 1..chi_so_cuoi chia thành so_doan segment, segment s bắt đầu tại 1 + s*K.
    const int64_t so_doan = static_cast<int64_t>((chi_so_cuoi + kich_thuoc_doan - 1) / kich_thuoc_doan);

    // Đặt lịch cho schedule(runtime). chunk <= 0 -> OpenMP dùng mặc định
    // (static: chia đều thành các khối liền nhau; dynamic/guided: chunk = 1).
    omp_sched_t kieu_omp = omp_sched_static;
    if (lich.kieu == KieuLich::Dynamic) kieu_omp = omp_sched_dynamic;
    else if (lich.kieu == KieuLich::Guided) kieu_omp = omp_sched_guided;
    omp_set_schedule(kieu_omp, lich.chunk);
    const double init_s = dong_ho.seconds();

    dong_ho.reset();
    uint64_t dem = 1;  // số nguyên tố 2

    #pragma omp parallel num_threads(chon_so_thread(so_luong_thread))
    {
        // Bộ đệm segment RIÊNG của mỗi thread, cấp phát một lần, dùng lại cho mọi segment.
        vector<unsigned char> khoi(kich_thuoc_doan);

        #pragma omp for schedule(runtime) reduction(+:dem)
        for (int64_t s = 0; s < so_doan; ++s) {
            const uint64_t thap = 1 + static_cast<uint64_t>(s) * kich_thuoc_doan;
            const uint64_t cao = min(thap + kich_thuoc_doan - 1, chi_so_cuoi);
            dem += sang_mot_doan(thap, cao, cac_so_nt, khoi.data());
        }
    }
    const double comp_s = dong_ho.seconds();
    if (t_init) *t_init = init_s;
    if (t_compute) *t_compute = comp_s;
    return dem;
}