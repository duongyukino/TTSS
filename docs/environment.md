# Môi trường thí nghiệm

## Máy của Vo Xuan Tung
- CPU: 11th Gen Intel(R) Core(TM) i5-1135G7 @ 2.40GHz
- Số nhân vật lý / luồng: 4 / 8
- Cache: L1d 48 KB/nhân, L2 1.25 MB/nhân (tổng 5.0 MB), L3 8 MB dùng chung
- RAM: 8 GB
- Hệ điều hành: Windows 11 Home Single Language
- Môi trường build: MSYS2 UCRT64
- Compiler: g++ [14.2.0]
- Cờ tối ưu: -O3 -march=native -fopenmp
- Công cụ: CMake [3.29.2], OpenMP (Hỗ trợ sẵn bởi GCC)
- Ngày ghi: 15/11/2026
## Máy của Ha Van Duong
- CPU: Apple M4, 10 nhân vật lý / 10 luồng (4 nhân P + 6 nhân E)
- Cache (theo sysctl): L1d 64 KiB, L2 4 MiB
- RAM: 16 GiB
- Hệ điều hành: macOS 27.0.1 (26A434)
- Compiler: g++-16 (Homebrew GCC 16.2.0)
- Cờ tối ưu: -O3 -fopenmp
- Công cụ: CMake [4.5.0]
- Ngày ghi: 15/11/2026