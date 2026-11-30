#pragma once
#include <chrono>

// Đồng hồ đo thời gian dùng chung cho mọi bản cài đặt (đơn vị: giây).
class Timer {
public:
    Timer() { reset(); }
    void reset() { start_ = Clock::now(); }
    double seconds() const {
        return std::chrono::duration<double>(Clock::now() - start_).count();
    }
private:
    using Clock = std::chrono::steady_clock;
    Clock::time_point start_;
};
