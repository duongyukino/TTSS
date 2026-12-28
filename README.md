# Tính toán song song: Sàng số nguyên tố và tích vô hướng

Đồ án Tính toán song song, gồm hai bài:

- Sàng số nguyên tố phân đoạn (Segmented Sieve)
- Tích vô hướng của hai vector

Nhóm gồm 2 người.

## Thành viên

| Họ tên | GitHub | Máy |
|---|---|---|
| Ha Van Duong | @duongyukino | macOS |
| Vo Xuan Tung | @XuanTung21 | Windows |

## Quy ước làm việc

1. **Không push trực tiếp vào `main`.** Mọi thay đổi đi qua nhánh riêng và Pull Request (PR).
2. **Đặt tên nhánh:** `feat/<tên-việc>` (tính năng), `fix/<tên-lỗi>` (sửa lỗi), `docs/<tên>` (tài liệu).
3. **Mỗi PR gắn với một Issue** (ghi `Closes #<số>` trong mô tả PR).
4. **Người kia review** và approve trước khi merge. Không tự merge PR của chính mình.
5. **Commit nhỏ, message rõ nghĩa**, ví dụ: `Add segmented sieve with odd-only storage`.
6. **Không dùng squash cho PR lớn** để giữ lịch sử commit của từng người. Chọn "Create a merge commit".
7. **Mỗi lần dùng AI:** ghi ngay vào `AI_USAGE.md`, không để cuối kỳ.
8. **Mã ngoài:** ghi nguồn và giấy phép vào `THIRD_PARTY.md`.
9. Dữ liệu lớn không commit; chỉ commit script sinh dữ liệu.

## Cấu trúc dự án

```text
src/
  sieve/       Cài đặt tuần tự và song song của sàng số nguyên tố
  dot/         Cài đặt tuần tự và song song của tích vô hướng
tests/         Kiểm thử sàng và tích vô hướng
scripts/       Build, đo và vẽ biểu đồ
results/       Dữ liệu thô và bảng tổng hợp
report/        Ảnh biểu đồ cho báo cáo
docs/          Thông tin môi trường thí nghiệm
```

## Yêu cầu

- CMake 3.16 trở lên
- Trình biên dịch C++17
- OpenMP
- Python 3 và thư viện `matplotlib` để vẽ biểu đồ
- Trên macOS: GCC từ Homebrew, ví dụ `g++-16`

## Build

Trên macOS:

```bash
bash scripts/build.sh
```

Trên Windows/MSYS2 hoặc Linux:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
```

Script build ở macOS tự chọn GCC hỗ trợ OpenMP. Apple Clang mặc định không cung cấp OpenMP sẵn.

## Chạy kiểm thử

```bash
ctest --test-dir build --output-on-failure
```

Chạy riêng kiểm thử tích vô hướng:

```bash
./build/test_dot
```

## Chạy benchmark tích vô hướng

Chương trình benchmark nhận thuật toán, kích thước vector, số thread và số lần đo:

```bash
./build/dot_bench --algo seq --n 50000000 --threads 1 --runs 5
./build/dot_bench --algo d1 --n 50000000 --threads 8 --runs 5
./build/dot_bench --algo d2 --n 50000000 --threads 8 --runs 5
./build/dot_bench --algo d2pad --n 50000000 --threads 8 --runs 5
```

Các thuật toán D3 có thể chọn lịch và vector hóa:

```bash
./build/dot_bench --algo d3:static --n 50000000 --threads 8 --runs 5
./build/dot_bench --algo d3:dynamic:4096 --n 50000000 --threads 8 --runs 5
./build/dot_bench --algo d3:dynamic:4096:simd --n 50000000 --threads 8 --runs 5
```

Vẽ lại hai biểu đồ kết quả tích vô hướng:

```bash
python3 scripts/analyze.py results/dot/raw/dot_mac-m4_20261228_071047.csv
python3 scripts/plot_dot.py
```

Biểu đồ PNG và PDF được lưu trong `report/figures/`. Bảng tổng hợp được lưu trong `results/summary/`.

## Chạy benchmark sàng số nguyên tố

Chạy toàn bộ kịch bản đo:

```bash
bash scripts/run_sieve.sh
```

Chạy nhanh để kiểm tra:

```bash
bash scripts/run_sieve.sh --quick
```

Tổng hợp dữ liệu và vẽ biểu đồ:

```bash
python3 scripts/analyze.py
python3 scripts/plot.py
```

## Quy tắc dữ liệu

- Lưu dữ liệu thô do benchmark sinh ra trong `results/*/raw/`.
- Lưu bảng thống kê median, min, max và speedup trong `results/summary/`.
- Không commit dữ liệu quá lớn hoặc file sinh ra không cần thiết.
- Mọi số đo nên ghi rõ máy, ngày đo, compiler, cờ tối ưu và số lần chạy.