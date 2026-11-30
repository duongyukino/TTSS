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

## Tuyên bố
Nhóm chịu trách nhiệm về tính đúng đắn, bản quyền, số liệu thực nghiệm và mọi nội dung đã nộp.