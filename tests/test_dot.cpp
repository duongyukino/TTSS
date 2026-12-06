#include "dot/seq/dot_seq.hpp"
#include <vector>
#include <cmath>
#include <iostream>
#include <algorithm>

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

    // Kich ban 3b (ca bien): n = 0 -> dap an 0.0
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

    if (so_loi > 0) {
        cerr << "Tong ket: " << so_loi << " test FAIL.\n";
        return 1;
    }

    cout << "Tat ca cac test deu PASS!\n";
    return 0;
}