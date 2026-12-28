cmake_minimum_required(VERSION 3.16)
project(ParallelSieveDot CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release)
endif()
# Cùng một bộ cờ cho mọi phiên bản để so sánh công bằng.
set(CMAKE_CXX_FLAGS_RELEASE "-O3")

option(USE_NATIVE_ARCH "Thêm -march=native" OFF)
if(USE_NATIVE_ARCH)
  add_compile_options(-march=native)
endif()

find_package(OpenMP REQUIRED)

include_directories(${CMAKE_SOURCE_DIR}/src)

# ---------------------------------------------------------------- dot
add_library(dot_seq src/dot/seq/dot_seq.cpp)
add_library(dot_par src/dot/par/dot_par.cpp)
target_link_libraries(dot_par PUBLIC OpenMP::OpenMP_CXX)

add_executable(dot_bench src/dot/dot_main.cpp)
target_link_libraries(dot_bench PRIVATE dot_seq dot_par OpenMP::OpenMP_CXX)

# ---------------------------------------------------------------- sieve
add_library(sieve_seq src/sieve/seq/sieve_seq.cpp)
add_library(sieve_par src/sieve/par/sieve_par.cpp)
target_link_libraries(sieve_par PUBLIC OpenMP::OpenMP_CXX)
add_executable(sieve_bench src/sieve/sieve_main.cpp)
target_link_libraries(sieve_bench PRIVATE sieve_seq sieve_par)
target_link_libraries(sieve_bench PRIVATE OpenMP::OpenMP_CXX)

# ---------------------------------------------------------------- tests
enable_testing()

add_executable(test_sieve tests/test_sieve.cpp)
target_link_libraries(test_sieve PRIVATE sieve_seq sieve_par)
add_test(NAME test_sieve COMMAND test_sieve)

add_executable(test_dot tests/test_dot.cpp)
target_link_libraries(test_dot PRIVATE dot_seq dot_par OpenMP::OpenMP_CXX)
add_test(NAME test_dot COMMAND test_dot)
