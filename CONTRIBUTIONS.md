# Đóng góp của từng thành viên

| STT | Tên thành viên | MSSV | Nhiệm vụ đảm nhiệm |
|---|---|---|---|
| 1 | Hà Văn Dương | 20237319 | - Dựng khung dự án và cấu hình CMake.<br>- Cài đặt sàng cơ bản và sàng phân đoạn tuần tự (S0, S1).<br>- Phân tích số liệu và vẽ biểu đồ phần sàng.<br>- Cài đặt bản song song, kiểm thử, thực nghiệm và viết báo cáo phần tích vô hướng (Phụ lục A). |
| 2 | Võ Xuân Tùng | 20237402 | - Cài đặt các bản sàng song song bằng OpenMP (P1, P2, P3).<br>- Viết script, kiểm thử và chạy thực nghiệm phần sàng.<br>- Viết báo cáo phần sàng (Chương 1 đến 7).<br>- Cài đặt bản tuần tự của tích vô hướng. |

## Tổng quan công việc

### Sàng số nguyên tố phân đoạn

- Hai thành viên cùng triển khai và kiểm thử các bản tuần tự và song song.
- Dữ liệu thí nghiệm, script đo/analyze/plot và biểu đồ được lưu trong repo để tái lập thí nghiệm.

### Tích vô hướng của hai vector

- D0: bản tuần tự dùng làm mốc.
- D1: `parallel for` với `reduction`.
- D2: tổng riêng, có và không có padding để quan sát false sharing.
- D3: static/dynamic, tùy chọn chunk và `simd`.
- Dữ liệu M4, script vẽ và biểu đồ PNG/PDF được lưu trong `results/dot/`, `results/summary/` và `report/figures/`.

## Quy tắc xác nhận

- Không push trực tiếp vào `main`.
- Thay đổi được tạo trên nhánh riêng, gửi PR và được thành viên còn lại review.
- Người tạo PR không tự merge PR của chính mình.
- Commit và báo cáo thí nghiệm cần ghi rõ máy, compiler, cờ tối ưu và kết quả kiểm thử.