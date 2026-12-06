## Lịch sử

### 1
- Thời gian: 15/11/2026
- Người sử dụng: Ha Van Duong
- Công cụ/mô hình: Claude (Anthropic)
- Mục đích: Lập kế hoạch dự án, cấu trúc repo, quy trình Git, thiết kế thí nghiệm
- Prompt hoặc tóm tắt prompt: Hỏi cách thiết lập dự án nhóm 2 người cho đề tài sàng nguyên tố phân đoạn theo yêu cầu của đề
- Kết quả: Cấu trúc thư mục, quy trình làm việc, danh sách Issues, lộ trình
- Phần đã sử dụng: Cấu trúc thư mục, quy ước nhánh/PR, bảng phân công
- Chỉnh sửa của nhóm: Bỏ bước bật branch protection vì repo private gói Free không hỗ trợ, thay bằng quy ước trong README
- Kiểm chứng: Đối chiếu với yêu cầu trong đề, thử trực tiếp các lệnh git trên máy
- Commit/issue liên quan: docs/workflow-rules

### 2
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

### 3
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

ba### 4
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

### 5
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

## Tuyên bố
Nhóm chịu trách nhiệm về tính đúng đắn, bản quyền, số liệu thực nghiệm và mọi nội dung đã nộp.