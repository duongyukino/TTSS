# AI_USAGE

## Lịch sử

### 1
- Thời gian: 15/11/2026
- Người sử dụng: Ha Van Duong
- Công cụ/mô hình: Claude (Anthropic)
- Mục đích: Lập kế hoạch dự án nhóm 2 người; cấu trúc repo; quy trình Git; thiết kế thí nghiệm cho sàng phân đoạn
- Prompt hoặc tóm tắt prompt: Dán yêu cầu của đề, hỏi cách thiết lập dự án làm việc nhóm; sau đó cung cấp Chủ đề 3 (sàng số nguyên tố phân đoạn) và hỏi cách tạo dự án
- Kết quả: Cấu trúc thư mục, quy ước nhánh/Pull Request, danh sách phiên bản S0, S1, P1-P3, thiết kế khảo sát segment/schedule/cache, mẫu AI_USAGE.md/CONTRIBUTIONS.md
- Phần đã sử dụng: Cấu trúc thư mục, quy ước nhánh/PR, danh sách phiên bản và hướng khảo sát
- Chỉnh sửa của nhóm: Không bật branch protection vì repo private gói Free không thực thi ruleset (xác nhận qua cảnh báo trên GitHub), thay bằng quy ước trong README
- Kiểm chứng: Đối chiếu với yêu cầu của đề; thao tác git thực tế trên máy, log commit/PR trên GitHub
- Commit/issue liên quan: 131c532, 88e4ec3 (PR #1)

### 2
- Thời gian: 15/11/2026
- Người sử dụng: Ha Van Duong
- Công cụ/mô hình: Claude (Anthropic)
- Mục đích: Hướng dẫn thao tác Git/GitHub và cài môi trường macOS
- Prompt hoặc tóm tắt prompt: Hỏi chỗ chạy lệnh commit khung, cấu hình git user, xử lý .DS_Store, lỗi khi dán lệnh có chú thích, cách chạy OpenMP trên macOS
- Kết quả: Các lệnh git, cách dùng g++-16 của Homebrew với -fopenmp, lệnh sysctl lấy thông tin CPU
- Phần đã sử dụng: Các lệnh git; lệnh kiểm tra OpenMP và sysctl
- Chỉnh sửa của nhóm: Đổi sang dùng g++-16 sau khi phát hiện máy đã cài; tự đọc thông số phần cứng từ máy
- Kiểm chứng: Chạy chương trình thử OpenMP (in threads = 10); số liệu CPU/RAM/cache lấy trực tiếp từ sysctl
- Commit/issue liên quan: 22d0759 (PR #4)

### 3
- Thời gian: 30/11/2026
- Người sử dụng: Ha Van Duong
- Công cụ/mô hình: Claude (Anthropic)
- Mục đích: Chia công việc cho 2 người (bài chung tích vô hướng, bài riêng sàng phân đoạn); tạo Issue, nhãn, milestone và mô tả
- Prompt hoặc tóm tắt prompt: Hỏi cách chia việc để cả hai đều lập trình tuần tự và song song; hỏi nơi lưu công việc; xin danh sách nhãn, milestone và mô tả Issue
- Kết quả: Phương án phân công chéo, bảng Issue/nhãn/milestone, nội dung mô tả 19 Issue
- Phần đã sử dụng: Phân công chéo và nội dung Issue
- Kiểm chứng: Hai thành viên cùng xác nhận phân công 

### 4
- Thời gian: 30/11/2026
- Người sử dụng: Ha Van Duong
- Công cụ/mô hình: Claude (Anthropic)
- Mục đích: Viết khung build (CMake, timer, bộ đọc tham số, hai chương trình main khung, scripts/build.sh)
- Prompt hoặc tóm tắt prompt: Xin CMakeLists.txt, timer.hpp và main khung chạy được trên macOS và MSYS2, chia thư mục theo bài
- Kết quả: CMakeLists.txt, src/common/timer.hpp, src/common/args.hpp, dot_main.cpp, sieve_main.cpp, header chữ ký hàm, scripts/build.sh
- Phần đã sử dụng: Toàn bộ khung, sau khi đọc và hiểu từng file
- Kiểm chứng: Build và chạy thành công trên macOS (g++ 16.2.0, OpenMP 5.2); bạn cùng nhóm build trên MSYS2 UCRT64 [điền kết quả thật] rồi approve và merge PR #6
- Commit/issue liên quan: 8e6d353 (PR #6)

### 5
- Thời gian: 30/11/2026
- Người sử dụng: Ha Van Duong
- Công cụ/mô hình: Claude (Anthropic)
- Mục đích: Viết sàng cơ sở S0, sàng phân đoạn S1 (chỉ lưu số lẻ) và test_sieve
- Prompt hoặc tóm tắt prompt: Xin sieve_seq.cpp (S0, S1), test_sieve.cpp và cập nhật CMake/CTest
- Kết quả: sieve_seq.cpp, tests/test_sieve.cpp, đoạn thêm vào CMakeLists.txt
- Phần đã sử dụng: [điền: toàn bộ hay một phần]
- Kiểm chứng: [điền sau khi chạy: ctest, π(10^7)=664579, thử thêm kích thước segment lạ; bạn cùng nhóm chạy ctest trên MSYS2]
- Commit/issue liên quan: [điền sau khi tạo PR feat/sieve-seq]

### 6
- Thời gian: 30/11/2026
- Người sử dụng: Vo Xuan Tung
- Công cụ/mô hình: Antigravity (Gemini)
- Mục đích: Xác định nhiệm vụ trên nhánh feat/dot-seq, xử lý merge conflict trên nhánh main, tìm hiểu cấu trúc tách file .hpp/.cpp.
- Prompt hoặc tóm tắt prompt: Hỏi nhiệm vụ hiện tại của thành viên, cách xử lý xung đột git pull origin main ở docs/environment.md, và giải thích vai trò của dot_seq.hpp, dot_seq.cpp, dot_main.cpp
- Kết quả: Hướng dẫn lệnh git reset về origin/main, giải thích cơ chế header/source (#pragma once, <cstddef>) và cách cài đặt dot_seq
- Phần đã sử dụng: Quy trình đồng bộ git, cấu trúc cài đặt D0 trong src/dot/seq/dot_seq.cpp
- Chỉnh sửa của nhóm: Tự kiểm thử build trên MSYS2 UCRT64 và tự viết/điều chỉnh code trong nhánh feat/dot-seq
- Kiểm chứng: Biên dịch và chạy thử dot_bench.exe, sieve_bench.exe trên MSYS2 UCRT64 (g++ 14.2.0, OpenMP 4.5)
- Commit/issue liên quan: feat/dot-seq

### 7
- Thời gian: 03/12/2026
- Người sử dụng: Vo Xuan Tung
- Công cụ/mô hình: Antigravity (Gemini)
- Mục đích: Review mã nguồn tự viết cho dot_seq.cpp và giải thích các khái niệm C++ liên quan (const double*, std::size_t, lỗi vòng lặp/cú pháp)
- Prompt hoặc tóm tắt prompt: Gửi đoạn code dot_seq tự viết nhờ rà lỗi, hỏi lý do dùng const double* thay cho double* và ý nghĩa của std::size_t
- Kết quả: Danh sách lỗi cần sửa (chữ ký hàm khớp header, điều kiện dừng i < n, phép nhân thay cho phép cộng, bỏ hàm main trùng, kiểu biến lặp std::size_t) và giải thích khái niệm const double*, std::size_t
- Phần đã sử dụng: Góp ý sửa lỗi và kiến thức về const double*, std::size_t
- Chỉnh sửa của nhóm: Tự sửa lại toàn bộ code trong src/dot/seq/dot_seq.cpp theo các lỗi đã được chỉ ra
- Kiểm chứng: Đã rà soát lại khớp với khai báo trong src/dot/seq/dot_seq.hpp (sẽ biên dịch và chạy ctest sau khi hoàn thành test_dot.cpp)
- Commit/issue liên quan: feat/dot-seq

### 8
- Thời gian: 03/12/2026
- Người sử dụng: Vo Xuan Tung
- Công cụ/mô hình: Antigravity (Gemini)
- Mục đích: Tìm hiểu quy trình kiểm thử tự động bằng CTest, cấu hình CMakeLists.txt, công thức sai số tương đối, thuật toán cộng Kahan và xử lý lỗi biên dịch ban đầu của tests/test_dot.cpp
- Prompt hoặc tóm tắt prompt: Gửi yêu cầu Issue của nhánh feat/dot-seq, hỏi từng bước cách viết test_dot.cpp, nhờ rà lỗi bản nháp đầu tiên (dùng cin, lỗi gọi hàm), hỏi nguyên nhân báo không tìm thấy dot/seq/dot_seq.hpp và giải thích vai trò của CMakeLists.txt, scripts/build.sh và MSYS2 UCRT64
- Kết quả: Giải thích mã thoát 0/1 của ctest, công thức sai số tương đối, thuật toán cộng Kahan, 3 dòng cấu hình CTest trong CMakeLists.txt và luồng build trên MSYS2 UCRT64
- Phần đã sử dụng: Cấu hình CTest trong CMakeLists.txt, ý tưởng công thức sai số tương đối và cộng Kahan, sửa lỗi gọi hàm và bỏ cin trong tests/test_dot.cpp
- Chỉnh sửa của nhóm: Tự cập nhật CMakeLists.txt, tự viết bản thử đầu tiên cho kịch bản vector toàn 1 trong tests/test_dot.cpp và tự build chạy thử trên MSYS2 UCRT64
- Kiểm chứng: Biên dịch thành công bằng bash scripts/build.sh và chạy ./build/test_dot.exe trên MSYS2 UCRT64 ra đúng kết quả 100
- Commit/issue liên quan: feat/dot-seq

### 9
- Thời gian: 06/12/2026
- Người sử dụng: Vo Xuan Tung
- Công cụ/mô hình: Antigravity (Gemini)
- Mục đích: Review hàm xap_xi_bang, dot_seq_kahan và toàn bộ các kịch bản kiểm thử trong tests/test_dot.cpp trước khi chạy ctest
- Prompt hoặc tóm tắt prompt: Nhờ kiểm tra 2 hàm xap_xi_bang và dot_seq_kahan tự viết, rà lỗi cách kiểm tra kịch bản 1, hỏi nên dừng sớm hay chạy hết các kịch bản rồi tổng kết, nhắc lại các kịch bản còn lại theo Issue và rà soát toàn bộ tests/test_dot.cpp
- Kết quả: Chỉ ra lỗi nhầm dấu + thay vì * trong dot_seq_kahan, lỗi gọi xap_xi_bang không kiểm tra bằng if ở kịch bản 1, tư vấn dùng biến đếm so_loi để chạy đủ các kịch bản rồi tổng kết, và xác nhận bộ test đã đầy đủ theo Issue
- Phần đã sử dụng: Góp ý sửa lỗi dấu * trong dot_seq_kahan, cấu trúc kiểm tra if (!xap_xi_bang(...)) với biến đếm so_loi, danh sách kiểm tra đối chiếu với Issue
- Chỉnh sửa của nhóm: Tự sửa dot_seq_kahan, tự hoàn thiện đủ 6 kịch bản (test_1 đến test_5, gồm ca biên n = 0) trong tests/test_dot.cpp và chạy kiểm thử
- Kiểm chứng: Biên dịch bằng bash scripts/build.sh, chạy ./build/test_dot.exe (pass tất cả kịch bản) và ctest --test-dir build --output-on-failure (pass 100%) trên MSYS2 UCRT64 (Windows 11, g++ 14.2.0)
- Commit/issue liên quan: feat/dot-seq

### 10
- Thời gian: 11/12/2026
- Người sử dụng: Vo Xuan Tung
- Công cụ/mô hình: Antigravity (Gemini)
- Mục đích: Xử lý xung đột (merge conflict) ở CMakeLists.txt trên PR #26 (feat/sieve-seq) và kiểm tra quy trình Approve/Merge PR trên GitHub
- Prompt hoặc tóm tắt prompt: Gửi ảnh conflict ở CMakeLists.txt của PR #26 hỏi cách xử lý, sau đó hỏi cách review, approve và merge PR đúng quy ước nhóm
- Kết quả: Giải thích nguyên nhân conflict (cả test_dot và test_sieve cùng thêm cuối CMakeLists.txt), hướng dẫn chọn Accept both changes, kéo nhánh về test ctest trên MSYS2 UCRT64 rồi Approve qua mục Review changes và Merge bằng Create a merge commit
- Phần đã sử dụng: Hướng dẫn xử lý conflict và các bước test/review/approve PR #26
- Chỉnh sửa của nhóm: Tự thao tác giải quyết conflict, kéo nhánh feat/sieve-seq về chạy build/test và thực hiện Approve + Merge trên GitHub
- Kiểm chứng: Biên dịch và chạy ctest trên MSYS2 UCRT64 (Windows 11, g++ 14.2.0) pass 100% cả test_sieve và test_dot; PR #26 đã merge sạch vào main
- Commit/issue liên quan: PR #26 (feat/sieve-seq)

### 11
- Thời gian: 11/12/2026
- Người sử dụng: Vo Xuan Tung
- Công cụ/mô hình: Antigravity (Gemini)
- Mục đích: Thiết kế kiến trúc sàng số nguyên tố song song (P1, P2, P3) theo PCAM, rà soát header sieve_par.hpp và phần khởi tạo sieve_par.cpp
- Prompt hoặc tóm tắt prompt: Gửi yêu cầu Issue nhánh feat/sieve-par, hỏi mối liên hệ giữa thiết kế P1-P3 với quy trình PCAM, nhờ kiểm tra sieve_par.hpp, hỏi phân biệt LichOmp với const LichOmp&, và hỏi về việc dùng lại hàm sang_so_nguyen_to_co_so cùng hàm can_bac_hai_nguyen trong sieve_par.cpp
- Kết quả: Giải thích ánh xạ 4 bước PCAM vào P1/P2/P3, hướng dẫn bổ sung khai báo sang_phan_doan_song_song vào sieve_par.hpp, giải thích truyền tham trị vs tham chiếu hằng cho struct nhỏ, từ khóa static tránh trùng ký hiệu và 2 vòng while chỉnh sai số sqrt
- Phần đã sử dụng: Góp ý hoàn thiện chữ ký hàm trong src/sieve/par/sieve_par.hpp, kiến thức về OpenMP cơ bản và hàm phụ static cho bước sàng cơ sở
- Chỉnh sửa của nhóm: Tự tạo nhánh feat/sieve-par, tự thiết kế và chỉnh sửa src/sieve/par/sieve_par.hpp và bắt đầu viết src/sieve/par/sieve_par.cpp
- Kiểm chứng: Đối chiếu chữ ký và logic với yêu cầu Issue và bản tuần tự src/sieve/seq/sieve_seq.cpp (sẽ biên dịch và kiểm thử ctest sau khi hoàn tất P1, P2, P3)
- Commit/issue liên quan: feat/sieve-par

### 12
- Thời gian: 11/12/2026
- Người sử dụng: Vo Xuan Tung
- Công cụ/mô hình: Antigravity (Gemini)
- Mục đích: Review từng phần cài đặt doc_lich, mo_ta_lich, P1 (sang_co_ban_song_song) và P2/P3 (sang_phan_doan_song_song) trong src/sieve/par/sieve_par.cpp và rà soát race condition
- Prompt hoặc tóm tắt prompt: Gửi các phần code vừa viết trong sieve_par.cpp nhờ kiểm tra lỗi chữ ký hàm, ranh giới chia khối, race condition và hỏi các việc còn lại theo Issue feat/sieve-par
- Kết quả: Phát hiện lỗi không khớp chữ ký mo_ta_lich(const LichOmp&) với sieve_par.hpp, xác nhận tính an toàn không race condition của P1 (khối rời [thap, cao)) và P2/P3 (bộ đệm riêng theo thread, schedule(runtime), reduction(+:dem))
- Phần đã sử dụng: Góp ý sửa chữ ký mo_ta_lich và hướng dẫn cấu trúc vòng lặp segment với bộ đệm riêng cho từng thread
- Chỉnh sửa của nhóm: Tự sửa chữ ký mo_ta_lich và tự hoàn thiện toàn bộ P1, P2, P3 trong src/sieve/par/sieve_par.cpp
- Kiểm chứng: Biên dịch thành công thư viện libsieve_par.a trên MSYS2 UCRT64 (Windows 11, g++ 14.2.0) không có lỗi hay cảnh báo
- Commit/issue liên quan: feat/sieve-par

### 13
- Thời gian: 11/12/2026
- Người sử dụng: Vo Xuan Tung
- Công cụ/mô hình: Antigravity (Gemini)
- Mục đích: Cấu hình CMakeLists.txt cho thư viện sieve_par, review src/sieve/sieve_main.cpp hỗ trợ --threads/--segment/--schedule và phân biệt phạm vi Issue feat/sieve-par với feat/sieve-bench
- Prompt hoặc tóm tắt prompt: Nhờ hỗ trợ sửa CMakeLists.txt nối sieve_par vào sieve_bench và test_sieve, gửi mã nguồn sieve_main.cpp nhờ kiểm tra, hỏi ý nghĩa kết quả chạy thử 5 lệnh sieve_bench.exe và hỏi sự khác nhau giữa Issue feat/sieve-bench với feat/sieve-par
- Kết quả: Chỉnh sửa CMakeLists.txt (thêm target sieve_par link OpenMP::OpenMP_CXX và ghép vào sieve_bench, test_sieve), xác nhận sieve_main.cpp đúng logic và đổi dấu phẩy CSV, giải thích chi phí khởi tạo thread (warm-up) và tách bạch phạm vi 2 Issue
- Phần đã sử dụng: Chỉnh sửa trực tiếp trên CMakeLists.txt và góp ý rà soát sieve_main.cpp
- Chỉnh sửa của nhóm: Tự lưu sieve_main.cpp, build và chạy kiểm thử 5 cấu hình (s1, p1, p2, p3 dynamic,4, p3 guided) trên MSYS2 UCRT64
- Kiểm chứng: Tất cả 5 cấu hình trên N = 10^6 đều trả về đúng pi(10^6) = 78498 và đúng định dạng CSV trên MSYS2 UCRT64 (g++ 14.2.0)
- Commit/issue liên quan: feat/sieve-par

### 14
- Thời gian: 11/12/2026
- Người sử dụng: Vo Xuan Tung
- Công cụ/mô hình: Antigravity (Gemini)
- Mục đích: Bổ sung bộ kiểm thử tự động cho các bản song song (P1, P2, P3, doc_lich và rà race condition) vào tests/test_sieve.cpp
- Prompt hoặc tóm tắt prompt: Hỏi các nội dung cần kiểm thử cho phần song song trong tests/test_sieve.cpp và nhờ bổ sung trực tiếp các bài test song song vào file
- Kết quả: Bổ sung vào tests/test_sieve.cpp các nhóm test: test_doc_lich(), đối chiếu P1/P2/P3 với pi(N) chuẩn tới 10^7 trên 1/2/4/8 threads và nhiều segment/lịch, so khớp với sieve_seq trên N = 0..200, và lặp 10 lần ở N = 10^6 trên 2/4/8 threads để rà race condition
- Phần đã sử dụng: Toàn bộ phần test song song bổ sung vào tests/test_sieve.cpp (giữ nguyên toàn bộ test tuần tự ban đầu)
- Chỉnh sửa của nhóm: Tự biên dịch và chạy toàn bộ bộ kiểm thử bằng CTest trên máy Windows
- Kiểm chứng: bash scripts/build.sh và ctest --test-dir build --output-on-failure trên MSYS2 UCRT64 (Windows 11, g++ 14.2.0) đạt 100% tests passed (2/2: test_sieve 8.68s, test_dot 0.05s)
- Commit/issue liên quan: feat/sieve-par

### 15
- Thời gian: 12/12/2026
- Người sử dụng: Vo Xuan Tung
- Công cụ/mô hình: Antigravity (Gemini)
- Mục đích: Rà soát nội dung slide LaTeX Beamer của nhóm và cài đặt bộ đo thời gian tách t_init/t_compute/t_total kèm warm-up và xuất CSV chuẩn cho Issue #9 (feat/sieve-bench)
- Prompt hoặc tóm tắt prompt: Gửi nội dung slide LaTeX nhờ kiểm tra độ chính xác và các mục còn thiếu; sau đó đề nghị triển khai Issue #9 (đo riêng t_init, t_compute, t_total, chạy 1 lần warm-up, xuất CSV chuẩn algo,N,segment,schedule,threads,run,t_init,t_compute,t_total,count)
- Kết quả: Rà soát các mục TODO đã có số liệu thật trên slide (cache 48 KB / 1.25 MB, OpenMP 4.5, kết quả ctest MSYS2); bổ sung 2 tham số mặc định t_init/t_compute cho sang_co_ban, sang_phan_doan, sang_co_ban_song_song, sang_phan_doan_song_song và nâng cấp src/sieve/sieve_main.cpp hỗ trợ warm-up, kiểm tra nhất quán count và xuất 10 cột CSV
- Phần đã sử dụng: Toàn bộ chỉnh sửa trên sieve_seq.hpp/.cpp, sieve_par.hpp/.cpp, sieve_main.cpp và nhận xét rà soát slide
- Chỉnh sửa của nhóm: Tạo nhánh feat/sieve-bench, tự biên dịch, chạy benchmark thực tế trên N = 10^7 với s0, s1, p2 (5 lần chạy) và kiểm tra ctest trên MSYS2 UCRT64
- Kiểm chứng: Trên MSYS2 UCRT64 (Windows 11, g++ 14.2.0) với N = 10^7, cả s0 (~0.063s), s1 (~0.0040s), p2 4 threads (~0.0019s) đều in đúng 10 cột CSV và count = 664579; ctest pass 100% (2/2)
- Commit/issue liên quan: feat/sieve-bench

### 16
- Thời gian: 12/12/2026
- Người sử dụng: Vo Xuan Tung
- Công cụ/mô hình: Antigravity (Gemini)
- Mục đích: Thiết kế và viết script chạy thí nghiệm tự động scripts/run_sieve.sh (Issue #16 phần Sàng và khảo sát kích thước segment Issue #19), kiểm tra tính hợp lệ của file CSV thực nghiệm
- Prompt hoặc tóm tắt prompt: Gửi danh sách Issue #14–#19 nhờ xác định lộ trình và yêu cầu viết scripts/run_sieve.sh tự động quét thuật toán, kích thước N, kích thước segment, schedule và số thread rồi xuất CSV vào results/sieve/raw/
- Kết quả: File scripts/run_sieve.sh hỗ trợ cả Windows MSYS2 (3 cỡ N tới 5e8 an toàn cho 8 GB RAM, threads 1/2/4/8) và macOS M4 (tới 10^9, threads 1/2/4/6/8/10), quét 12 mốc segment 8 KiB–16 MiB, chống chạy trùng cấu hình, có chế độ --quick
- Phần đã sử dụng: Toàn bộ scripts/run_sieve.sh
- Chỉnh sửa của nhóm: Tạo nhánh feat/sieve-scripts, tự chạy kiểm tra --quick, sau đó tắt ứng dụng nền (VS Code, trình duyệt) và chạy đo thực tế đầy đủ trên máy Windows i5-1135G7 (MSYS2 UCRT64)
- Kiểm chứng: Sinh thành công results/sieve/raw/sieve_win-i5_20261212_165227.csv gồm 475 dòng (95 cấu hình x 5 lần), 0 dòng sai count (pi(10^7)=664579, pi(10^8)=5761455, pi(5e8)=26355867); thấy rõ điểm tối ưu 48 KB khớp L1d của i5-1135G7
- Commit/issue liên quan: Issue #16, Issue #19 (feat/sieve-scripts)

### 17
- Thời gian: 12/12/2026
- Người sử dụng: Vo Xuan Tung
- Công cụ/mô hình: Antigravity (Gemini)
- Mục đích: Chuẩn hóa yêu cầu đầu vào/đầu ra cho scripts/analyze.py (Issue #17) và scripts/plot.py (Issue #18, #19), đối chiếu kiểm chứng 5 nhận xét phản biện trên số liệu thật, và khắc phục sai lệch đo 5 lịch / cờ biên dịch
- Prompt hoặc tóm tắt prompt: Hỏi danh sách file cần đọc để triển khai analyze.py và plot.py trên dữ liệu máy Windows; sau khi hoàn thiện scripts/analyze.py, scripts/plot.py và sinh biểu đồ thì gửi 5 nhận xét phản biện (nhiễu đo lịch 4 thread, lý do 32x của s1, mốc 48 KB vs 32 KiB, bão hòa p1, lệch cờ -march=native) nhờ kiểm tra lại trên số liệu và chỉnh lại script đo xen kẽ
- Kết quả: Tài liệu tóm tắt yêu cầu đầu vào/đầu ra cho analyze.py và plot.py; bảng đối chiếu xác nhận cả 5 nhận xét kỹ thuật khớp số liệu thật; sửa cờ -O3 -fopenmp trong docs/environment.md và bổ sung hàm run_sched_interleaved (đo xen kẽ 5 lịch, chống trùng cấu hình) trong scripts/run_sieve.sh
- Phần đã sử dụng: Bản tóm tắt yêu cầu đầu vào/đầu ra, nhận xét đối chiếu số liệu, chỉnh sửa docs/environment.md và phần nâng cấp đo xen kẽ trong scripts/run_sieve.sh
- Chỉnh sửa của nhóm: Tự triển khai và tích hợp scripts/analyze.py, scripts/plot.py, chạy tạo bảng tổng hợp và 4 cặp biểu đồ PDF/PNG; tự đánh giá chất lượng biểu đồ để phát hiện 5 vấn đề kỹ thuật và lỗi trùng run; trực tiếp chạy lại bộ đo xen kẽ trên Windows i5-1135G7
- Kiểm chứng: Chạy python scripts/analyze.py --self-test (pass toàn bộ công thức), đối chiếu trực tiếp kết quả trong results/summary/sieve_win-i5_summary.csv và kiểm tra 8 file biểu đồ PDF/PNG trong results/figures/; xác nhận bản đo xen kẽ loại bỏ hiện tượng nhảy 21 ms ở dynamic:1 và dynamic:16
- Commit/issue liên quan: Issue #17, Issue #18, Issue #19 (feat/sieve-scripts)
### 18
- Thời gian: 26/12/2026
- Người sử dụng: Ha Van Duong
- Công cụ/mô hình: Claude (Anthropic)
- Mục đích: Rà soát và giải thích code sàng tuần tự S0, S1 (sieve_seq.cpp) và file tests/test_sieve.cpp
- Prompt hoặc tóm tắt prompt: Dán code sang_co_ban và sang_phan_doan nhờ rà lỗi; hỏi giải thích từng dòng, ý nghĩa vector<uint32_t> và vector<unsigned char>, cách in danh sách số nguyên tố sau khi sàng; dán test_sieve.cpp hỏi nội dung từng nhóm test
- Kết quả: Nhận xét logic đúng ở các trường hợp biên; gợi ý thiếu #include <cstdint>, nguy cơ tràn i * i khi N rất lớn, cách lưu sẵn vị trí bắt đầu của từng nguyên tố để tránh phép % ở mỗi đoạn; giải thích chi tiết từng dòng kèm ví dụ chạy tay N = 30; mẫu thêm tham số tùy chọn ds_nt để in danh sách nguyên tố
- Phần đã sử dụng: [điền: gợi ý nào đã áp dụng vào code, gợi ý nào không]
- Chỉnh sửa của nhóm: [điền]
- Kiểm chứng: Đối chiếu ví dụ N = 30 với π(30) = 10; code vẫn được kiểm bằng bộ test π(N) chuẩn trong tests/test_sieve.cpp [điền: kết quả ctest sau khi áp dụng gợi ý, nếu có]
- Commit/issue liên quan: [điền, nếu có thay đổi code]

### 19
- Thời gian: 26/12/2026
- Người sử dụng: Ha Van Duong
- Công cụ/mô hình: Claude (Anthropic)
- Mục đích: Đánh giá slide của nhóm, soạn kịch bản thuyết trình, giải thích thuật ngữ, phân biệt kiểm thử và thực nghiệm
- Prompt hoặc tóm tắt prompt: Gửi file PDF slide nhờ đánh giá; xin kịch bản thuyết trình theo từng slide; hỏi ý nghĩa các thuật ngữ (static, segment, dynamic, cache, speedup, PCAM...); hỏi sự khác nhau giữa phần kiểm thử và phần thực nghiệm
- Kết quả: Danh sách điểm cần sửa (bảng số liệu segment thiếu 3 hàng, giải thích speedup siêu tuyến tính của P1 ở N = 10^7, điểm 64 KiB chậm hơn 48 KiB và 1 MiB, lỗi chính tả "cớ", thiếu slide hạn chế và hướng phát triển); kịch bản thuyết trình chia theo hai người; bảng thuật ngữ; bảng so sánh kiểm thử và thực nghiệm
- Phần đã sử dụng: [điền: những điểm đã sửa trong slide, phần kịch bản đã dùng]
- Chỉnh sửa của nhóm: Số liệu trong slide do nhóm tự đo (results/sieve/raw/sieve_win-i5_20261212_165227.csv); AI không đo hay sửa số liệu. [điền: các nhận xét của AI mà nhóm không áp dụng và lý do]
- Kiểm chứng: Đối chiếu từng nhận xét của AI với số liệu thật trong slide và file CSV tổng hợp [điền: những nhận xét đã đối chiếu]
- Commit/issue liên quan: [điền, nếu có]

### 20
- Thời gian: 26/12/2026
- Người sử dụng: Ha Van Duong
- Công cụ/mô hình: Claude (Anthropic)
- Mục đích: Cài đặt tích vô hướng song song D1, D2, D3 theo Issue #12 (nhánh feat/dot-par), hỗ trợ --algo và --threads trong dot_bench
- Prompt hoặc tóm tắt prompt: Gửi ảnh Issue #12, cây thư mục src/ và tests/, nội dung dot_main.cpp, args.hpp, dot_seq.hpp, tests/test_dot.cpp, CMakeLists.txt; nhờ viết code và ghép vào repo
- Kết quả: src/dot/par/dot_par.hpp và dot_par.cpp (D1 reduction; D2 partial[t] có và không padding; D3 schedule static/dynamic và simd); dot_main.cpp mới đọc --algo dạng seq|d1|d2|d2pad|d3:<static|dynamic>[:chunk][:simd]; mở rộng tests/test_dot.cpp với kịch bản 6 (so khớp dot_seq, sai số 1e-9, 19 biến thể, n biên, 1 đến 8 thread), 7 (đáp án 2n) và 8 (chạy lặp ra soát race); CMakeLists.txt tách thư viện dot_seq và dot_par
- Phần đã sử dụng: Toàn bộ dot_par.hpp/.cpp, dot_main.cpp, phần test song song bổ sung vào test_dot.cpp (giữ nguyên các kịch bản 1 đến 5 do Vo Xuan Tung viết), CMakeLists.txt. Không sửa dot_seq.hpp/.cpp và args.hpp
- Chỉnh sửa của nhóm: Tự tạo file, tự build, tự chạy; thay đổi cách mã hóa tùy chọn D3 vào chuỗi --algo vì parse_args đọc theo cặp khóa-giá trị [điền: nếu nhóm sửa thêm gì khác]
- Kiểm chứng: AI tự build và chạy test trên máy 1 nhân trong môi trường của AI (ctest pass); ThreadSanitizer cho kết quả chưa kết luận (báo race ở reduction, nhiều khả năng báo nhầm do libgomp, chưa xác minh, chạy quá thời gian cho phép). Nhóm tự build bằng CMake trên macOS và chạy dot_bench với d1 ở 4 thread, d2 và d2pad ở 1, 2, 4, 8 thread, sai số tương đối bằng 0 ở mọi lượt đo [điền: kết quả ctest trên máy nhóm; bạn cùng nhóm đã review PR chưa]
- Commit/issue liên quan: 4c72c47, Issue #12 (feat/dot-par) [điền: số PR]

### 21
- Thời gian: 26/12/2026
- Người sử dụng: Ha Van Duong
- Công cụ/mô hình: Claude (Anthropic)
- Mục đích: Sửa D2 để quan sát được false sharing và diễn giải số liệu đo của bài tích vô hướng
- Prompt hoặc tóm tắt prompt: Gửi kết quả chạy dot_bench với d1, d2, d2pad (4 thread, N = 5·10^7) nhận thấy d2 ngang d2pad; sau khi nhận bản sửa, gửi tiếp kết quả d2 và d2pad ở 1, 2, 4, 8 thread nhờ diễn giải
- Kết quả: Chẩn đoán bản D2 ban đầu không lộ false sharing vì -O3 giữ tổng trong thanh ghi, padding 64 byte không đủ cho cache line 128 byte của Apple Silicon và bài toán nghẽn băng thông bộ nhớ; bản sửa dot_par.cpp ghi qua con trỏ volatile và alignas(128); bảng diễn giải: d2 chậm hơn d2pad 4,1% (2 thread), 2,5% (4 thread), 12,4% (8 thread), ngang nhau ở 1 thread; đoạn kết luận mẫu cho phần D2
- Phần đã sử dụng: Bản dot_par.cpp đã sửa; bảng so sánh và tính speedup/efficiency từ số liệu nhóm gửi
- Chỉnh sửa của nhóm: Tự chạy lại toàn bộ phép đo trên máy macOS sau khi sửa code
- Kiểm chứng: Số liệu 1, 2, 4, 8 thread do nhóm đo trực tiếp (median của 5 lần chạy, kết quả đúng 10^8). Phần giải thích vì sao hiệu ứng nhỏ (độ trễ phụ thuộc của volatile, kiến trúc cache) là giả thuyết của AI, nhóm chưa kiểm chứng bằng công cụ đo cache và đã ghi rõ trong báo cáo
- Commit/issue liên quan: 740ca78 (phần biểu đồ và kết quả M4 do nhóm tự làm), Issue #12 (feat/dot-par)

### 22
- Thời gian: 26/12/2026 và 28/12/2026
- Người sử dụng: Ha Van Duong
- Công cụ/mô hình: Claude (Anthropic)
- Mục đích: Hướng dẫn thao tác Git: tạo file, commit, push, gộp nhánh feat/dot-par vào main và xóa nhánh
- Prompt hoặc tóm tắt prompt: Hỏi lệnh tạo file mới, lệnh push lên GitHub, cách gộp và xóa nhánh; dán lại lỗi và kết quả git log/git remote -v khi gặp sự cố
- Kết quả: Các lệnh git; giải thích lỗi "no such file or directory" khi git rm xóa .gitkeep làm mất thư mục rỗng; cách gộp bằng Pull Request trên GitHub vì máy chưa cài gh
- Phần đã sử dụng: Các lệnh git và quy trình gộp qua Pull Request
- Chỉnh sửa của nhóm: Tự thao tác, tự gộp và xóa nhánh feat/dot-par [điền: PR số mấy, ai approve]
- Kiểm chứng: git log cho thấy các commit feat/dot-par nằm trong main; git branch -a chỉ còn main [điền: kết quả ctest trên main sau khi gộp]
- Commit/issue liên quan: Issue #12, [điền: số PR]

### 23
- Thời gian: 28/12/2026
- Người sử dụng: Ha Van Duong
- Công cụ/mô hình: Claude (Anthropic)
- Mục đích: Soạn và sửa báo cáo LaTeX môn Tính toán song song, gồm bìa, phần đầu và Phụ lục A (tích vô hướng)
- Prompt hoặc tóm tắt prompt: Dán main.tex của mẫu báo cáo môn khác nhờ chuyển sang môn Tính toán song song; gửi ảnh cây thư mục và bìa nhờ chỉnh vị trí hai logo; dán bia.tex và Phan_dau.tex nhờ sửa; hỏi cấu trúc chương và vị trí đặt phần tích vô hướng; nhờ viết mã LaTeX Phụ lục A; dán ảnh lỗi biên dịch; hỏi cách đẩy section sang trang mới
- Kết quả: main.tex (đổi học phần, đề tài, giảng viên, thành viên, thêm gói listings); bia.tex (logo căn giữa dưới đường kẻ ngang); Phan_dau.tex (sửa lỗi chính tả, bảng phân công dạng danh sách); Phụ lục.tex với các mục A.1 đến A.5, hai hình vẽ bằng TikZ, hai khung chờ ảnh và bảng có ô số liệu để điền; gợi ý cấu trúc 7 chương theo slide; cách dùng \Needspace
- Phần đã sử dụng: main.tex, bia.tex, Phan_dau.tex, Phụ lục.tex [điền: các chương 1 đến 7 do ai viết và có dùng AI không]
- Chỉnh sửa của nhóm: Tự điền số liệu, chèn ảnh, thay các ô đỏ trong Phụ lục A bằng số đo thật trên máy macOS; tự kiểm tra mã học phần MI4364 và bảng phân công; tự quyết định giữ phần tích vô hướng ở phụ lục theo yêu cầu giao cho nhóm
- Kiểm chứng: Biên dịch trên Overleaf; lỗi Misplaced \noalign và Extra alignment tab ở bảng trong Phan_dau.tex do AI dùng \raggedright thiếu \arraybackslash đã được phát hiện khi biên dịch và sửa lại. Các con số trong Phụ lục A đối chiếu với kết quả dot_bench của nhóm
- Commit/issue liên quan: [điền, nếu báo cáo được lưu trong repo]

### 24
- Thời gian: 28/12/2026
- Người sử dụng: Ha Van Duong
- Công cụ/mô hình: Claude (Anthropic)
- Mục đích: Soạn các mục nhật ký 18 đến 24 của file AI_USAGE.md cho phần tích vô hướng, báo cáo và tài liệu
- Prompt hoặc tóm tắt prompt: Nhờ viết nội dung AI usage log; sau đó dán file AI_USAGE.md hiện có để viết lại đúng khuôn
- Kết quả: Các mục 18 đến 24 theo khuôn của file, kèm các chỗ [điền] cho thông tin AI không biết
- Phần đã sử dụng: [điền]
- Chỉnh sửa của nhóm: Tự điền các chỗ [điền] theo thực tế và xóa những ý không đúng
- Kiểm chứng: Đối chiếu từng mục với lịch sử trò chuyện, git log và PR trên GitHub
- Commit/issue liên quan: [điền]

## Tuyên bố
Nhóm chịu trách nhiệm về tính đúng đắn, bản quyền, số liệu thực nghiệm và mọi nội dung đã nộp.