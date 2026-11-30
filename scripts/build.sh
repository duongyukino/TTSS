#!/usr/bin/env bash
set -e
cd "$(dirname "$0")/.."

if [ "$(uname)" = "Darwin" ]; then
  CXX_BIN="g++-16"            # GCC của Homebrew (Apple clang không có OpenMP sẵn)
  GEN=()
else
  CXX_BIN="g++"               # MSYS2 UCRT64 hoặc Linux
  case "$(uname -s)" in MINGW*|MSYS*) GEN=(-G "MinGW Makefiles");; *) GEN=();; esac
fi

cmake -S . -B build "${GEN[@]}" -DCMAKE_CXX_COMPILER="$CXX_BIN" -DCMAKE_BUILD_TYPE=Release "$@"
cmake --build build -j
