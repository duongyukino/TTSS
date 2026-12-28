#include "dot/seq/dot_seq.hpp"
#include "dot/par/dot_par.hpp"
#include <vector>
#include <cmath>
#include <iostream>
#include <algorithm>
#include <functional>
#include <string>
#include <utility>

using namespace std;

bool xap_xi_bang(double ket_qua_thuc, double dap_an_chuan, double nguong_sai_so = 1e-12) {
    double do_lech = fabs(ket_qua_thuc - dap_an_chuan);
    double mau_so = max(1.0, fabs(dap_an_chuan));
    return (do_lech / mau_so) <= nguong_sai_so;
}

double dot_seq_kahan(const double *a, const double *b, size_t n) {
    double sum = 0.0;
    double phan_bu = 0.0;

    for (size_t i = 0; i < n; i++) {
        double so_hang_bu = a[i] * b[i] - phan_bu;
        double tong_tam = sum + so_hang_bu;
        phan_bu = (tong_tam - sum) - so_hang_bu;
        sum = tong_tam;
    }
    return sum;
}

// ---------------------------------------------------------------------------
// Phan song song (issue #12: D1, D2, D3)
// ---------------------------------------------------------------------------

// Sai so tuong doi cho phep giua ban song song va dot_seq (theo tieu chi xong cua issue).
static const double NGUONG_SONG_SONG = 1e-9;

using HamDot = function<double(const double*, const double*, size_t, int)>;

// Danh sach moi bien the song song can kiem thu: {ten, ham goi}.
static vector<pair<string, HamDot>> danh_sach_thuat_toan() {
    vector<pair<string, HamDot>> ds;
    ds.push_back({"d1", [](const double* a, const double* b, size_t n, int t) {
        return dot_d1(a, b, n, t);
    }});
    ds.push_back({"d2", [](const double* a, const double* b, size_t n, int t) {
        return dot_d2(a, b, n, t, false);
    }});
    ds.push_back({"d2pad", [](const double* a, const double* b, size_t n, int t) {
        return dot_d2(a, b, n, t, true);
    }});
    for (KieuLichDot kieu : {KieuLichDot::Static, KieuLichDot::Dynamic}) {
        for (int chunk : {0, 1, 64, 4096}) {
            for (bool simd : {false, true}) {
                string ten = string("d3:") + (kieu == KieuLichDot::Static ? "static" : "dynamic") +
                             ":chunk" + to_string(chunk) + (simd ? ":simd" : "");
                ds.push_back({ten, [=](const double* a, const double* b, size_t n, int t) {
                    return dot_d3(a, b, n, t, kieu, chunk, simd);
                }});
            }
        }
    }
    return ds;
}

// So khop moi ban song song voi dot_seq cho nhieu n va nhieu so thread.
static int kiem_tra_song_song_so_khop_seq() {
    int so_loi = 0;
    const size_t cac_n[] = {0, 1, 2, 3, 7, 8, 9, 63, 64, 65, 1000, 4097, 100003};
    const int cac_thread[] = {1, 2, 3, 4, 8};
    const auto ds = danh_sach_thuat_toan();

    for (size_t n : cac_n) {
        vector<double> a(n), b(n);
        for (size_t i = 0; i < n; i++) {
            a[i] = static_cast<double>((i * 37) % 101) / 50.0 - 1.0;   // [-1, 1]
            b[i] = static_cast<double>((i * 53) % 97) / 48.0 - 1.0;    // [-1, 1]
        }
        const double chuan = dot_seq(a.data(), b.data(), n);

        for (int t : cac_thread) {
            for (const auto& [ten, ham] : ds) {
                double kq = ham(a.data(), b.data(), n, t);
                if (!xap_xi_bang(kq, chuan, NGUONG_SONG_SONG)) {
                    cerr << "FAIL " << ten << ": n=" << n << " threads=" << t
                         << " ket_qua=" << kq << " dot_seq=" << chuan << "\n";
                    so_loi++;
                }
            }
        }
    }
    if (so_loi == 0) cout << "PASS test_6: moi ban song song khop dot_seq (n nho/bien, 1..8 thread)\n";
    return so_loi;
}

// Dap an biet truoc: a = 1, b = 2 -> tong = 2n (chinh xac trong double).
static int kiem_tra_song_song_dap_an_chinh_xac() {
    int so_loi = 0;
    const size_t n = 1000000;
    vector<double> a(n, 1.0), b(n, 2.0);
    const double dap_an = 2.0 * static_cast<double>(n);
    const auto ds = danh_sach_thuat_toan();

    for (int t : {1, 2, 4, 8}) {
        for (const auto& [ten, ham] : ds) {
            double kq = ham(a.data(), b.data(), n, t);
            if (!xap_xi_bang(kq, dap_an, NGUONG_SONG_SONG)) {
                cerr << "FAIL test_7 " << ten << ": threads=" << t
                     << " ket_qua=" << kq << " ky_vong=" << dap_an << "\n";
                so_loi++;
            }
        }
    }
    if (so_loi == 0) cout << "PASS test_7: dap an chinh xac 2n voi n = 10^6\n";
    return so_loi;
}

// Chay lap nhieu lan de ra soat race condition (loi ngau nhien, co lan dung co lan sai).
static int kiem_tra_song_song_race() {
    int so_loi = 0;
    const size_t n = 500000;
    vector<double> a(n), b(n);
    for (size_t i = 0; i < n; i++) {
        a[i] = static_cast<double>((i * 37) % 101) / 50.0;
        b[i] = static_cast<double>((i * 53) % 97) / 48.0;
    }
    const double chuan = dot_seq(a.data(), b.data(), n);

    // Bo dynamic voi chunk 0 va 1 (rat cham, khong them gia tri cho viec ra soat race).
    vector<pair<string, HamDot>> ds;
    for (auto& p : danh_sach_thuat_toan()) {
        if (p.first.find("dynamic:chunk0") != string::npos ||
            p.first.find("dynamic:chunk1") != string::npos) continue;
        ds.push_back(p);
    }

    for (int lan = 0; lan < 10; lan++) {
        for (int t : {2, 4, 8}) {
            for (const auto& [ten, ham] : ds) {
                double kq = ham(a.data(), b.data(), n, t);
                if (!xap_xi_bang(kq, chuan, NGUONG_SONG_SONG)) {
                    cerr << "FAIL test_8 (race) " << ten << ": lan=" << lan << " threads=" << t
                         << " ket_qua=" << kq << " dot_seq=" << chuan << "\n";
                    so_loi++;
                }
            }
        }
    }
    if (so_loi == 0) cout << "PASS test_8: chay lap 10 lan x 2/4/8 thread, khong lech\n";
    return so_loi;
}

int main() {
    int so_loi = 0;

    // Kich ban 1: n = 100, a va b deu toan 1.0
    size_t n_1 = 100;
    vector<double> a_1(n_1, 1.0);
    vector<double> b_1(n_1, 1.0);

    double ket_qua_1 = dot_seq(a_1.data(), b_1.data(), n_1);
    double dap_an_1 = dot_seq_kahan(a_1.data(), b_1.data(), n_1);
    double dap_an_toan_1 = 100.0;

    if (!xap_xi_bang(ket_qua_1, dap_an_toan_1) || !xap_xi_bang(ket_qua_1, dap_an_1)) {
        cerr << "FAIL test_1: ket_qua_1 = " << ket_qua_1
             << ", dap_an_1 = " << dap_an_1
             << ", ky_vong_toan = " << dap_an_toan_1 << "\n";
        so_loi++;
    } else {
        cout << "PASS test_1: ket_qua_1 = " << ket_qua_1 << "\n";
    }

    // Kich ban 2: a[i] = i, b[i] = 1.0 voi n = 10 -> dap an n*(n-1)/2 = 45.0
    size_t n_2 = 10;
    vector<double> a_2(n_2);
    vector<double> b_2(n_2, 1.0);
    for (size_t i = 0; i < n_2; i++) {
        a_2[i] = static_cast<double>(i);
    }

    double ket_qua_2 = dot_seq(a_2.data(), b_2.data(), n_2);
    double dap_an_toan_2 = static_cast<double>(n_2 * (n_2 - 1) / 2);

    if (!xap_xi_bang(ket_qua_2, dap_an_toan_2)) {
        cerr << "FAIL test_2: ket_qua_2 = " << ket_qua_2
             << ", ky_vong_toan = " << dap_an_toan_2 << "\n";
        so_loi++;
    } else {
        cout << "PASS test_2: ket_qua_2 = " << ket_qua_2 << "\n";
    }

    // Kich ban 3: Vector 0 voi n = 50 -> dap an 0.0
    size_t n_3 = 50;
    vector<double> a_3(n_3, 0.0);
    vector<double> b_3(n_3, 5.0);

    double ket_qua_3 = dot_seq(a_3.data(), b_3.data(), n_3);
    double dap_an_toan_3 = 0.0;

    if (!xap_xi_bang(ket_qua_3, dap_an_toan_3)) {
        cerr << "FAIL test_3: ket_qua_3 = " << ket_qua_3
             << ", ky_vong_toan = " << dap_an_toan_3 << "\n";
        so_loi++;
    } else {
        cout << "PASS test_3: ket_qua_3 = " << ket_qua_3 << "\n";
    }

    // Kich ban 3b (TH bien): n = 0 -> dap an 0.0
    vector<double> a_empty;
    vector<double> b_empty;

    double ket_qua_3b = dot_seq(a_empty.data(), b_empty.data(), 0);
    double dap_an_toan_3b = 0.0;

    if (!xap_xi_bang(ket_qua_3b, dap_an_toan_3b)) {
        cerr << "FAIL test_3b (n=0): ket_qua_3b = " << ket_qua_3b
             << ", ky_vong_toan = " << dap_an_toan_3b << "\n";
        so_loi++;
    } else {
        cout << "PASS test_3b (n=0): ket_qua_3b = " << ket_qua_3b << "\n";
    }

    // Kich ban 4: n = 1 -> 3.5 * (-2.0) = -7.0
    vector<double> a_4 = {3.5};
    vector<double> b_4 = {-2.0};

    double ket_qua_4 = dot_seq(a_4.data(), b_4.data(), 1);
    double dap_an_toan_4 = -7.0;

    if (!xap_xi_bang(ket_qua_4, dap_an_toan_4)) {
        cerr << "FAIL test_4: ket_qua_4 = " << ket_qua_4
             << ", ky_vong_toan = " << dap_an_toan_4 << "\n";
        so_loi++;
    } else {
        cout << "PASS test_4: ket_qua_4 = " << ket_qua_4 << "\n";
    }

    // Kich ban 5: n le (n = 1001), co so thuc am/duong, so sanh voi Kahan
    size_t n_5 = 1001;
    vector<double> a_5(n_5);
    vector<double> b_5(n_5);
    for (size_t i = 0; i < n_5; i++) {
        double dau = (i % 2 == 0) ? 1.0 : -1.0;
        a_5[i] = dau * (static_cast<double>(i) * 0.1 + 0.3);
        b_5[i] = 1.0 / (static_cast<double>(i) + 1.0);
    }

    double ket_qua_5 = dot_seq(a_5.data(), b_5.data(), n_5);
    double dap_an_5 = dot_seq_kahan(a_5.data(), b_5.data(), n_5);

    if (!xap_xi_bang(ket_qua_5, dap_an_5)) {
        cerr << "FAIL test_5: ket_qua_5 = " << ket_qua_5
             << ", dap_an_5 (Kahan) = " << dap_an_5 << "\n";
        so_loi++;
    } else {
        cout << "PASS test_5: ket_qua_5 = " << ket_qua_5 << "\n";
    }

    // Kich ban 6, 7, 8: ban song song D1/D2/D3 (issue #12)
    so_loi += kiem_tra_song_song_so_khop_seq();
    so_loi += kiem_tra_song_song_dap_an_chinh_xac();
    so_loi += kiem_tra_song_song_race();

    if (so_loi > 0) {
        cerr << "Tong ket: " << so_loi << " test FAIL.\n";
        return 1;
    }

    cout << "Tat ca cac test deu PASS!\n";
    return 0;
}
