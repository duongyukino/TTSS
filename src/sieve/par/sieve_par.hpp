#pragma once
#include <cstdint>
#include <string>

// Kiểu lập lịch OpenMP cho vòng lặp qua các segment
enum class KieuLich { Static, Dynamic, Guided };

struct LichOmp {
    KieuLich kieu = KieuLich::Static;
    int chunk = 0;  // 0 = để OpenMP tự chọn
};


bool doc_lich(const std::string& s, LichOmp& ket_qua);

std::string mo_ta_lich(LichOmp lich);

// P1: sàng cơ sở song song. Mảng byte [0..N] chia thành các khối liền nhau,
// mỗi thread gạch bội của các số nguyên tố cơ sở trong khối của mình.
// so_luong_thread <= 0 nghĩa là dùng mặc định của OpenMP.
std::uint64_t sang_co_ban_song_song(std::uint64_t N, int so_luong_thread,
                                    double* t_init = nullptr,
                                    double* t_compute = nullptr);

// P2/P3: sàng phân đoạn song song, chỉ lưu số lẻ.
// Mỗi thread có bộ đệm segment riêng, đếm bằng reduction(+:dem).
std::uint64_t sang_phan_doan_song_song(std::uint64_t N, std::uint64_t byte_moi_doan,
                                       int so_luong_thread, LichOmp lich,
                                       double* t_init = nullptr,
                                       double* t_compute = nullptr);