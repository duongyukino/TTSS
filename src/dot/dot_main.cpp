#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <functional>
#include <string>
#include <vector>
#ifdef _OPENMP
#include <omp.h>
#endif
#include "common/args.hpp"
#include "common/timer.hpp"
#include "dot/seq/dot_seq.hpp"
#include "dot/par/dot_par.hpp"

// Tách "d3:dynamic:4096:simd" thành {"d3","dynamic","4096","simd"}.
static std::vector<std::string> tach(const std::string& s) {
    std::vector<std::string> kq;
    std::size_t dau = 0;
    while (true) {
        std::size_t vt = s.find(':', dau);
        kq.push_back(s.substr(dau, vt == std::string::npos ? vt : vt - dau));
        if (vt == std::string::npos) break;
        dau = vt + 1;
    }
    return kq;
}

static void huong_dan() {
    std::fprintf(stderr,
        "algo hop le: seq | d1 | d2 | d2pad | d3:<static|dynamic>[:chunk][:simd]\n");
}

int main(int argc, char** argv) {
    Args a = parse_args(argc, argv);
#ifdef _OPENMP
    omp_set_num_threads(a.threads);
#endif
    Timer t;
    std::vector<double> x(a.n, 1.0), y(a.n, 2.0);
    const double t_init = t.seconds();

    const double* px = x.data();
    const double* py = y.data();
    const std::size_t n = static_cast<std::size_t>(a.n);
    const int T = a.threads;

    // Chọn hàm cần chạy theo chuỗi algo.
    const std::vector<std::string> tk = tach(a.algo);
    std::function<double()> chay;

    if (tk[0] == "seq") {
        chay = [=] { return dot_seq(px, py, n); };
    } else if (tk[0] == "d1") {
        chay = [=] { return dot_d1(px, py, n, T); };
    } else if (tk[0] == "d2") {
        chay = [=] { return dot_d2(px, py, n, T, false); };
    } else if (tk[0] == "d2pad") {
        chay = [=] { return dot_d2(px, py, n, T, true); };
    } else if (tk[0] == "d3" && tk.size() >= 2 &&
               (tk[1] == "static" || tk[1] == "dynamic")) {
        const KieuLichDot kieu =
            (tk[1] == "static") ? KieuLichDot::Static : KieuLichDot::Dynamic;
        int chunk = (kieu == KieuLichDot::Static) ? 0 : 4096;
        bool simd = false;
        for (std::size_t i = 2; i < tk.size(); ++i) {
            if (tk[i] == "simd") simd = true;
            else chunk = std::atoi(tk[i].c_str());
        }
        chay = [=] { return dot_d3(px, py, n, T, kieu, chunk, simd); };
    } else {
        huong_dan();
        return 2;
    }

    // Dữ liệu x=1, y=2 nên đáp án đúng là 2n (chính xác trong double khi n < 2^52).
    const double mong_doi = 2.0 * static_cast<double>(n);

    chay();  // warm-up, không tính vào kết quả

    std::printf("algo,n,threads,run,t_init_s,t_compute_s,result,rel_err\n");
    int loi = 0;
    for (int r = 0; r < a.runs; ++r) {
        t.reset();
        const double kq = chay();
        const double t_compute = t.seconds();
        const double rel = (mong_doi == 0.0) ? std::fabs(kq)
                                             : std::fabs(kq - mong_doi) / mong_doi;
        if (rel > 1e-9) ++loi;
        std::printf("%s,%llu,%d,%d,%.6f,%.6f,%.12g,%.3e\n", a.algo.c_str(),
                    (unsigned long long)a.n, (a.algo == "seq") ? 1 : T, r, t_init,
                    t_compute, kq, rel);
    }
    if (loi) std::fprintf(stderr, "SAI KET QUA o %d/%d lan chay\n", loi, a.runs);
    return loi ? 1 : 0;
}
