#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."

# Tự nhận diện hệ điều hành, binary và cấu hình phần cứng mặc định.
OS_NAME="$(uname -s)"
if [ "$OS_NAME" = "Darwin" ]; then
  BIN="./build/sieve_bench"
  MACHINE="mac-m4"
elif [[ "$OS_NAME" == MINGW* || "$OS_NAME" == MSYS* ]]; then
  BIN="./build/sieve_bench.exe"
  MACHINE="win-i5"
else
  BIN="./build/sieve_bench"
  MACHINE="linux"
fi

QUICK=0
SCHEDULE_ONLY=0
RUNS=5

while [ $# -gt 0 ]; do
  case "$1" in
    --quick)
      QUICK=1
      RUNS=2
      shift
      ;;
    --schedule-only)
      SCHEDULE_ONLY=1
      shift
      ;;
    --runs)
      RUNS="$2"
      shift 2
      ;;
    --machine)
      MACHINE="$2"
      shift 2
      ;;
    *)
      echo "Tham so khong hop le: $1" >&2
      echo "Cach dung: bash scripts/run_sieve.sh [--quick] [--schedule-only] [--runs R] [--machine TEN]" >&2
      exit 1
      ;;
  esac
done

if [ ! -x "$BIN" ]; then
  echo "Khong tim thay $BIN. Hay chay 'bash scripts/build.sh' truoc." >&2
  exit 1
fi

mkdir -p results/sieve/raw
TIMESTAMP="$(date +%Y%m%d_%H%M%S)"
if [ "$SCHEDULE_ONLY" -eq 1 ]; then
  OUT="results/sieve/raw/schedule_${MACHINE}_${TIMESTAMP}.csv"
else
  OUT="results/sieve/raw/sieve_${MACHINE}_${TIMESTAMP}.csv"
fi

echo "algo,N,segment,schedule,threads,run,t_init,t_compute,t_total,count" > "$OUT"

# Chống chạy trùng tổ hợp (tương thích Bash 3.2 trên macOS).
SEEN="|"

run_cfg() {
  local algo="$1"
  local n="$2"
  local seg="$3"
  local sched="$4"
  local thr="$5"

  local key="${algo}_${n}_${seg}_${sched}_${thr}"
  case "$SEEN" in
    *"|${key}|"*) return 0 ;;
  esac
  SEEN="${SEEN}${key}|"

  echo "[run] algo=${algo} N=${n} seg=${seg} sched=${sched} threads=${thr} runs=${RUNS}"
  "$BIN" --algo "$algo" --n "$n" --segment "$seg" --schedule "$sched" --threads "$thr" --runs "$RUNS" \
    | tail -n +2 >> "$OUT"
}

# Đo 5 lịch xen kẽ qua từng vòng để tránh lệch do máy nóng / giảm xung giữa các nhóm.
run_sched_interleaved() {
  local scheds_fwd=("static" "dynamic,1" "dynamic,4" "dynamic,16" "guided")
  local scheds_rev=("guided" "dynamic,16" "dynamic,4" "dynamic,1" "static")
  for n in "${SCHED_N_LIST[@]}"; do
    for t in "${SCHED_THREADS[@]}"; do
      echo "[sched-interleaved] N=${n} seg=${DEFAULT_SEG} threads=${t} runs=${RUNS}"
      for r in $(seq 1 "$RUNS"); do
        local list=("${scheds_fwd[@]}")
        if [ $((r % 2)) -eq 0 ]; then
          list=("${scheds_rev[@]}")
        fi
        for sched in "${list[@]}"; do
          local algo="p3"
          if [ "$sched" = "static" ]; then algo="p2"; fi
          local key="${algo}_${n}_${DEFAULT_SEG}_${sched}_${t}"
          case "$SEEN" in
            *"|${key}|"*) ;;
            *) SEEN="${SEEN}${key}|" ;;
          esac
          "$BIN" --algo "$algo" --n "$n" --segment "$DEFAULT_SEG" --schedule "$sched" --threads "$t" --runs 1 \
            | tail -n +2 \
            | awk -F, -v r="$r" 'BEGIN{OFS=","} {$6=r; print}' >> "$OUT"
        done
      done
    done
  done
}

if [ "$QUICK" -eq 1 ]; then
  N_LIST=(1000000 10000000)
  SEG_LIST=(8192 32768 65536 1048576)
  THREADS_LIST=(1 2 4)
  PAR_THREADS=4
  SCHED_THREADS=(4)
  DEFAULT_SEG=32768
  SEG_N_LIST=(10000000)
  SCHED_N_LIST=(10000000)
elif [ "$OS_NAME" = "Darwin" ]; then
  # Máy macOS Apple M4 (10 nhân: 4P + 6E, 16 GiB RAM, L1d=64KiB, L2=4MiB).
  N_LIST=(10000000 100000000 500000000 1000000000)
  SEG_LIST=(8192 16384 32768 49152 65536 131072 262144 524288 1048576 2097152 4194304 16777216)
  THREADS_LIST=(1 2 4 6 8 10)
  PAR_THREADS=10
  SCHED_THREADS=(4 10)
  DEFAULT_SEG=65536
  SEG_N_LIST=(100000000 500000000)
  SCHED_N_LIST=(100000000 500000000 1000000000)
else
  # Máy Windows Core i5-1135G7 (4 nhân / 8 luồng, 8 GB RAM, L1d=48KB, L2=1.25MB).
  # Trên máy 8 GB RAM, s0/p1 dừng ở N = 5e8 (~500 MB) để tránh swap.
  N_LIST=(10000000 100000000 500000000)
  SEG_LIST=(8192 16384 32768 49152 65536 131072 262144 524288 1048576 2097152 4194304 16777216)
  THREADS_LIST=(1 2 4 8)
  PAR_THREADS=4
  SCHED_THREADS=(4 8)
  DEFAULT_SEG=32768
  SEG_N_LIST=(100000000 500000000)
  SCHED_N_LIST=(100000000 500000000)
fi

echo "=== Bat dau thi nghiem Sieve -> $OUT ==="

if [ "$SCHEDULE_ONLY" -eq 1 ]; then
  run_sched_interleaved
  echo "=== Hoan tat do 5 lich xen ke! Da luu tai: $OUT ==="
  exit 0
fi

# 1. Baseline (s0) vs Phan doan tuan tu (s1) ở 1 thread
for n in "${N_LIST[@]}"; do
  run_cfg "s0" "$n" 0 "-" 1
  run_cfg "s1" "$n" "$DEFAULT_SEG" "-" 1
done

# 2. So sánh 5 phương án lập lịch xen kẽ (đo trước segment sweep & p1 nặng để tránh trùng và tránh giảm xung nhiệt)
run_sched_interleaved

# 3. Khảo sát kích thước segment (8 KiB -> 16 MiB) cho s1 (1 thread) và p2 (PAR_THREADS)
for seg in "${SEG_LIST[@]}"; do
  run_cfg "s1" "${SEG_N_LIST[0]}" "$seg" "-" 1
  for n in "${SEG_N_LIST[@]}"; do
    run_cfg "p2" "$n" "$seg" "static" "$PAR_THREADS"
  done
done

# 4. Speedup & Efficiency theo số thread cho p1, p2, p3
for n in "${N_LIST[@]}"; do
  for t in "${THREADS_LIST[@]}"; do
    run_cfg "p1" "$n" 0 "-" "$t"
    run_cfg "p2" "$n" "$DEFAULT_SEG" "static" "$t"
    run_cfg "p3" "$n" "$DEFAULT_SEG" "dynamic,4" "$t"
    run_cfg "p3" "$n" "$DEFAULT_SEG" "guided" "$t"
  done
done

echo "=== Hoan tat! Da luu ket qua tai: $OUT ==="
