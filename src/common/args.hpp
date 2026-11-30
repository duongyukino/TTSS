#pragma once
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <string>

// Tham số dòng lệnh chung: --algo X --n N --threads T --runs R [--segment BYTES] [--schedule S]
struct Args {
    std::string algo = "seq";
    std::uint64_t n = 1000000;
    int threads = 1;
    int runs = 5;
    std::uint64_t segment = 32768;      // byte (dùng cho sieve)
    std::string schedule = "static";    // static | dynamic | guided (dùng cho sieve)
};

inline Args parse_args(int argc, char** argv) {
    Args a;
    for (int i = 1; i + 1 < argc; i += 2) {
        const char* k = argv[i];
        const char* v = argv[i + 1];
        if (!std::strcmp(k, "--algo")) a.algo = v;
        else if (!std::strcmp(k, "--n")) a.n = std::strtoull(v, nullptr, 10);
        else if (!std::strcmp(k, "--threads")) a.threads = std::atoi(v);
        else if (!std::strcmp(k, "--runs")) a.runs = std::atoi(v);
        else if (!std::strcmp(k, "--segment")) a.segment = std::strtoull(v, nullptr, 10);
        else if (!std::strcmp(k, "--schedule")) a.schedule = v;
    }
    return a;
}
