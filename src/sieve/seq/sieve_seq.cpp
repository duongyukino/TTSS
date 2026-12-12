#include "sieve/seq/sieve_seq.hpp"
#include "common/timer.hpp"
#include <algorithm>
#include <cmath>
#include <vector>

using namespace std;

// Sàng các số nguyên tố <= gioi_han (dùng cho số nguyên tố cơ sở).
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

// S0: sàng Eratosthenes cơ sở, mảng byte [0..N].
uint64_t sang_co_ban(uint64_t N, double* t_init, double* t_compute) {
    if (N < 2) {
        if (t_init) *t_init = 0.0;
        if (t_compute) *t_compute = 0.0;
        return 0;
    }
    Timer dong_ho;
    vector<unsigned char> la_hop_so(N + 1, 0);
    const double init_s = dong_ho.seconds();

    dong_ho.reset();
    uint64_t dem = 0;
    for (uint64_t i = 2; i <= N; ++i) {
        if (!la_hop_so[i]) {
            ++dem;
            for (uint64_t j = i * i; j <= N; j += i) la_hop_so[j] = 1;
        }
    }
    const double comp_s = dong_ho.seconds();
    if (t_init) *t_init = init_s;
    if (t_compute) *t_compute = comp_s;
    return dem;
}

// S1: sàng phân đoạn, chỉ lưu số lẻ. Chỉ số idx ứng với số lẻ 2*idx+1.
uint64_t sang_phan_doan(uint64_t N, uint64_t byte_moi_doan,
                        double* t_init, double* t_compute) {
    if (N < 2) {
        if (t_init) *t_init = 0.0;
        if (t_compute) *t_compute = 0.0;
        return 0;
    }
    uint64_t dem = 1;                      // số nguyên tố 2
    if (N < 3) {
        if (t_init) *t_init = 0.0;
        if (t_compute) *t_compute = 0.0;
        return dem;
    }

    Timer dong_ho;
    uint64_t can_n = static_cast<uint64_t>(sqrt(static_cast<long double>(N)));
    while (can_n * can_n > N) --can_n;
    while ((can_n + 1) * (can_n + 1) <= N) ++can_n;
    vector<uint32_t> cac_so_nt = sang_so_nguyen_to_co_so(can_n);  // gồm cả 2, bỏ qua khi sàng lẻ

    const uint64_t kich_thuoc_doan = max<uint64_t>(byte_moi_doan, 1);
    const uint64_t chi_so_cuoi = (N - 1) / 2;               // idx lớn nhất, số 2*idx+1 <= N
    vector<unsigned char> khoi(kich_thuoc_doan);
    const double init_s = dong_ho.seconds();

    dong_ho.reset();
    for (uint64_t thap = 1; thap <= chi_so_cuoi; thap += kich_thuoc_doan) {
        uint64_t cao = min(thap + kich_thuoc_doan - 1, chi_so_cuoi);
        uint64_t do_dai = cao - thap + 1;
        fill(khoi.begin(), khoi.begin() + do_dai, 0);

        for (uint32_t p : cac_so_nt) {
            if (p == 2) continue;
            uint64_t p_binh_phuong = static_cast<uint64_t>(p) * p;
            if (p_binh_phuong > 2 * cao + 1) break;
            uint64_t chi_so_dau = (p_binh_phuong - 1) / 2;  // chỉ số của p*p
            uint64_t bat_dau;
            if (chi_so_dau >= thap) {
                bat_dau = chi_so_dau;
            } else {
                uint64_t du = (thap - chi_so_dau) % p;      // bước nhảy giữa các bội lẻ là p
                bat_dau = (du == 0) ? thap : thap + (p - du);
            }
            for (uint64_t j = bat_dau; j <= cao; j += p) khoi[j - thap] = 1;
        }
        for (uint64_t k = 0; k < do_dai; ++k) dem += (khoi[k] == 0);
    }
    const double comp_s = dong_ho.seconds();
    if (t_init) *t_init = init_s;
    if (t_compute) *t_compute = comp_s;
    return dem;
}