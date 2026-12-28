# Mã và công cụ bên thứ ba

Repo này chủ yếu sử dụng thư viện chuẩn C++, OpenMP và công cụ phát triển nền tảng. Không sao chép mã nguồn bên thứ ba vào phần cài đặt thuật toán.

| Công cụ/thư viện | Mục đích | Ghi chú |
|---|---|---|
| C++ Standard Library | Container, toán học và tiện ích C++17 | Được cung cấp bởi trình biên dịch |
| OpenMP | Song song hóa sàng và tích vô hướng | API chuẩn của compiler/runtime OpenMP |
| CMake | Cấu hình và build CMake | Công cụ build của dự án |
| Matplotlib | Vẽ biểu đồ PNG/PDF | Phụ thuộc Python tùy chọn cho script phân tích và vẽ |
| Python standard library | Đọc CSV, tổng hợp thống kê | Các module `csv`, `statistics`, `pathlib`, ... |
| GCC/g++ | Biên dịch mã C++ và hỗ trợ OpenMP | Dùng trên macOS và Windows/MSYS2 |
| Apple sysctl | Thu thập thông tin CPU/cache trên macOS | Chỉ dùng để ghi môi trường thí nghiệm |

## Matplotlib

- Sử dụng: `scripts/plot.py`, `scripts/plot_dot.py`
- Giấy phép: Matplotlib License (PSF-based license)
- Trang chính: https://matplotlib.org/

Tài liệu và dữ liệu thí nghiệm do nhóm tự tạo. Kết quả benchmark không gắn với mã nguồn hoặc tài nguyên có bản quyền của bên thứ ba ngoài các công cụ liệt kê trên.