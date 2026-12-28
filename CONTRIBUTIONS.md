# Đóng góp của từng thành viên

| STT | Tên thành viên | MSSV | Nhiệm vụ đảm nhiệm |
|---|---|---|---|
| 1 | Hà Văn Dương | 20237319 | Dựng khung dự án và cấu hình CMake. Cài đặt, kiểm thử sàng tuần tự (S0, S1). Cài đặt, kiểm thử tích vô hướng song song (D1--D3). Thực nghiệm, vẽ biểu đồ và viết báo cáo phần tích vô hướng (Phụ lục A). |
| 2 | Võ Xuân Tùng | 20237402 | Cài đặt, kiểm thử sàng song song bằng OpenMP (P1--P3). Cài đặt, kiểm thử tích vô hướng tuần tự (D0). Thực nghiệm, vẽ biểu đồ và viết báo cáo phần sàng (Chương 1 đến 7). |

## Tổng quan công việc

### Sàng số nguyên tố phân đoạn

**Hà Văn Dương**

- Dựng khung dự án, CMake, cấu trúc thư mục và giao diện dòng lệnh chung.
- Cài đặt hai bản tuần tự S0 và S1; S1 lưu chỉ số lẻ và chỉ thực hiện sàng trên nửa khoảng.
- Viết kiểm thử sàng tuần tự, gồm giá trị pi(N) chuẩn, trường hợp biên và đối chiếu S0/S1.
- Cài đặt script build và hỗ trợ cấu hình CMake/CTest trên macOS.
- Phân tích dữ liệu sàng, đối chiếu kết quả với lý thuyết và tham gia tổng hợp biểu đồ.

**Võ Xuân Tùng**

- Cài đặt ba bản song song P1, P2, P3 bằng OpenMP.
- Thiết kế lịch static/dynamic/guided, phân đoạn công việc, bộ đệm riêng và schedule(runtime).
- Viết kiểm thử P1/P2/P3, gồm đối chiếu sàng tuần tự, giá trị pi(N), nhiều segment/schedule/thread và rà race condition.
- Viết `sieve_main`, thu thập `t_init`, `t_compute`, `t_total`, warm-up và đầu ra CSV chuẩn.
- Viết `run_sieve.sh`, `analyze.py`, `plot.py`; chạy thí nghiệm trên Windows i5-1135G7 và lưu dữ liệu thô/tổng hợp.
- Viết và hoàn thiện phần báo cáo sàng (Chương 1 đến 7).

### Tích vô hướng của hai vector

**Hà Văn Dương**

- Cài đặt ba bản song song D1, D2, D3 trong `dot_par.cpp`.
- D1 dùng `parallel for` với `reduction`; D2 quan sát false sharing bằng tổng riêng có và không có padding; D3 hỗ trợ static/dynamic, chunk và `simd`.
- Cập nhật `dot_main` để chọn thuật toán bằng `--algo`, hỗ trợ số thread và hỗ trợ năm lần đo thực nghiệm.
- Sửa D2 bằng con trỏ `volatile` và `alignas(128)` để thu được hiệu ứng false sharing thật.
- Chạy thí nghiệm D1/D2/D3 trên Apple M4, lưu dữ liệu thô/tổng hợp và tạo biểu đồ PNG/PDF.
- Viết/hoàn thiện Phụ lục A: số liệu, bảng, phân tích false sharing, speedup và giới hạn băng thông.

**Võ Xuân Tùng**

- Cài đặt bản tuần tự D0 trong `dot_seq.cpp`, gồm vector toàn một, dãy chỉ số, vector không, `n=0`, `n=1` và tham chiếu cộng Kahan.
- Viết các kịch bản kiểm thử đầu tiên của `test_dot.cpp` và tham gia xác định tiêu chí sai số tương đối.
- Kiểm thử build và chạy benchmark trên MSYS2 UCRT64/Windows i5-1135G7.
- Rà soát kết quả D0 và hỗ trợ kiểm tra tính đúng của các bản song song.

**Mốc thuật toán chung**

- D0: tích tuần tự làm mốc so sánh.
- D1: `parallel for` với `reduction(+:sum)`.
- D2: tổng riêng theo thread, có và không có padding để quan sát false sharing.
- D3: chọn lịch `static/dynamic`, chunk và tùy chọn `simd`.

## Quy tắc xác nhận

- Không push trực tiếp vào `main`.
- Thay đổi được tạo trên nhánh riêng, gửi PR và được thành viên còn lại review.
- Người tạo PR không tự merge PR của chính mình.
- Commit và báo cáo thí nghiệm cần ghi rõ máy, compiler, cờ tối ưu và kết quả kiểm thử.