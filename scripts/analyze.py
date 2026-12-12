"""Tổng hợp CSV đo thô thành bảng thống kê (Issue #17).

Cách dùng:
    python scripts/analyze.py                      # lấy file sieve_*.csv mới nhất
    python scripts/analyze.py duong/dan/raw.csv    # chỉ định file (Sieve hoặc Dot)
    python scripts/analyze.py --self-test          # tự kiểm tra công thức

Kết quả: results/summary/<bài>_<máy>_summary.csv, thời gian tính bằng giây.

Ý nghĩa các cột speedup (đều tính trên median của t_total, cùng N):
    speedup_vs_s0   T(s0, 1 thread) / T(cấu hình)
    speedup_vs_s1   T(s1, segment chuẩn, 1 thread) / T(cấu hình); trống với s0 và p1
    speedup         bằng một trong hai cột trên, cột `baseline` ghi rõ so với bản nào:
                    s0, p1 -> s0;  s1, p2, p3 -> s1
    efficiency      speedup / threads
Với bài Dot, baseline là bản tuần tự d0 (hoặc s0/seq) và chỉ có speedup, efficiency.
"""
import argparse
import csv
import re
import statistics
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
RAW_DIR = ROOT / "results" / "sieve" / "raw"
SUMMARY_DIR = ROOT / "results" / "summary"

KEY = ("algo", "N", "segment", "schedule", "threads")
DEFAULT_SEGMENT = 32768
# Các bản sàng cả mảng [0..N] so với s0; các bản phân đoạn so với s1.
WHOLE_ARRAY = {"s0", "basic", "p1"}
SEQ_WHOLE = {"s0", "basic"}
SEQ_SEGMENTED = {"s1", "seq", "segmented"}
DOT_BASELINES = ("d0", "s0", "seq", "dot_seq")

FIELDS = [
    *KEY, "runs", "median", "min", "max", "q1", "q3", "iqr", "std",
    "median_t_init", "median_t_compute",
    "baseline", "speedup", "efficiency", "speedup_vs_s0", "speedup_vs_s1", "count",
]


def describe(values):
    """median, min, max, q1, q3, iqr, std của một dãy số đo.

    Tứ phân vị nội suy tuyến tính (giống mặc định của NumPy/Excel QUARTILE.INC),
    std là độ lệch chuẩn mẫu (chia cho n - 1).
    """
    if len(values) > 1:
        q1, _, q3 = statistics.quantiles(values, n=4, method="inclusive")
        std = statistics.stdev(values)
    else:
        q1 = q3 = values[0]
        std = 0.0
    return {
        "runs": len(values), "median": statistics.median(values),
        "min": min(values), "max": max(values),
        "q1": q1, "q3": q3, "iqr": q3 - q1, "std": std,
    }


def read_raw(path):
    """Đọc CSV thô, trả về (danh sách dòng, có phải bài Sieve không)."""
    with open(path, newline="", encoding="utf-8-sig") as f:
        reader = csv.DictReader(f)
        columns = reader.fieldnames or []
        raw = list(reader)
    missing = {"algo", "threads", "t_total"} - set(columns)
    if not {"N", "n"} & set(columns):
        missing.add("N")
    if missing:
        raise ValueError(f"{path}: thiếu cột {', '.join(sorted(missing))}")
    if not raw:
        raise ValueError(f"{path}: không có dòng dữ liệu nào")

    def number(r, name):
        return float(r[name]) if r.get(name) else None

    rows = []
    for line, r in enumerate(raw, start=2):
        try:
            rows.append({
                "algo": r["algo"],
                "N": int(r.get("N") or r["n"]),
                "segment": int(r.get("segment") or 0),
                "schedule": r.get("schedule") or "-",
                "threads": int(r["threads"]),
                "run": r.get("run"),
                "t_init": number(r, "t_init"),
                "t_compute": number(r, "t_compute"),
                "t_total": float(r["t_total"]),
                "count": r.get("count") or "",
            })
        except (KeyError, TypeError, ValueError) as e:
            raise ValueError(f"{path}, dòng {line}: dữ liệu không hợp lệ ({e})") from e
    return rows, "segment" in columns


def find_s1_segment(summary):
    """Segment chuẩn của s1: mốc được đo ở nhiều cỡ N nhất, ưu tiên 32768 khi bằng nhau.

    Script đo dùng 32768 trên Windows và 65536 trên máy M4.
    """
    sizes = {}
    for r in summary:
        if r["algo"] in SEQ_SEGMENTED and r["threads"] == 1:
            sizes.setdefault(r["segment"], set()).add(r["N"])
    if not sizes:
        return None
    return max(sizes, key=lambda s: (len(sizes[s]), s == DEFAULT_SEGMENT, -s))


def summarize(rows, is_sieve=True, baseline_segment=None):
    """Gom nhóm theo cấu hình rồi tính thống kê, speedup và efficiency."""
    groups = {}
    for r in rows:
        groups.setdefault(tuple(r[k] for k in KEY), []).append(r)

    summary = []
    for key, g in groups.items():
        cfg = ",".join(map(str, key))
        runs = [r["run"] for r in g if r["run"] is not None]
        if len(set(runs)) != len(runs):
            raise ValueError(f"Cấu hình {cfg} có số thứ tự run bị lặp (dữ liệu trùng?)")
        counts = {r["count"] for r in g}
        if len(counts) > 1:
            raise ValueError(f"Cấu hình {cfg} có count không nhất quán: {sorted(counts)}")
        out = dict(zip(KEY, key), **describe([r["t_total"] for r in g]))
        for name in ("t_init", "t_compute"):
            values = [r[name] for r in g if r[name] is not None]
            out[f"median_{name}"] = statistics.median(values) if values else None
        out["count"] = counts.pop()
        summary.append(out)

    if is_sieve:
        per_n = {}
        for r in summary:
            per_n.setdefault(r["N"], set()).add(r["count"])
        for n, counts in per_n.items():
            if len(counts) > 1:
                raise ValueError(f"N={n}: các bản cho count khác nhau: {sorted(counts)}")
        add_sieve_speedup(summary, baseline_segment)
    else:
        add_dot_speedup(summary)
    summary.sort(key=lambda r: tuple(r[k] for k in KEY))
    return summary


def ratio(base, r):
    return base / r["median"] if base is not None and r["median"] > 0 else None


def set_primary(r, label, speedup):
    r["baseline"] = label if speedup is not None else ""
    r["speedup"] = speedup
    r["efficiency"] = speedup / r["threads"] if speedup is not None else None


def add_sieve_speedup(summary, segment):
    if segment is None:
        segment = find_s1_segment(summary)
    s0 = {r["N"]: r["median"] for r in summary if r["algo"] in SEQ_WHOLE}
    s1 = {r["N"]: r["median"] for r in summary
          if r["algo"] in SEQ_SEGMENTED and r["segment"] == segment}
    for r in summary:
        whole = r["algo"] in WHOLE_ARRAY
        r["speedup_vs_s0"] = ratio(s0.get(r["N"]), r)
        r["speedup_vs_s1"] = None if whole else ratio(s1.get(r["N"]), r)
        if whole:
            set_primary(r, "s0", r["speedup_vs_s0"])
        else:
            set_primary(r, f"s1(segment={segment})", r["speedup_vs_s1"])


def add_dot_speedup(summary):
    algos = {r["algo"] for r in summary}
    name = next((a for a in DOT_BASELINES if a in algos), None)
    if name is None:
        print("Cảnh báo: không thấy bản tuần tự, bỏ trống speedup/efficiency", file=sys.stderr)
    base = {r["N"]: r["median"] for r in summary if r["algo"] == name and r["threads"] == 1}
    for r in summary:
        r["speedup_vs_s0"] = r["speedup_vs_s1"] = None
        set_primary(r, name, ratio(base.get(r["N"]), r))


def write_summary(summary, path):
    def fmt(v):
        if v is None:
            return ""
        return f"{v:.6f}" if isinstance(v, float) else v

    path.parent.mkdir(parents=True, exist_ok=True)
    with open(path, "w", newline="", encoding="utf-8") as f:
        writer = csv.writer(f, lineterminator="\n")
        writer.writerow(FIELDS)
        for r in summary:
            writer.writerow([fmt(r[k]) for k in FIELDS])


def newest_raw():
    """File mới nhất theo mốc thời gian trong tên (mtime bị đổi sau khi git clone)."""
    def stamp(p):
        m = re.search(r"_(\d{8}_\d{6})$", p.stem)
        return (m.group(1) if m else "", p.name)

    files = list(RAW_DIR.glob("sieve_*.csv"))
    if not files:
        raise ValueError(f"Không có file sieve_*.csv trong {RAW_DIR}")
    return max(files, key=stamp)


def self_test():
    """Đối chiếu với các giá trị tính tay trên dữ liệu giả lập."""
    def check(name, got, want):
        ok = got == want if isinstance(want, (str, type(None))) else abs(got - want) < 1e-9
        if not ok:
            raise AssertionError(f"{name}: được {got}, mong đợi {want}")
        print(f"  [OK] {name} = {got}")

    # {10,20,30,40,100}: đã xáo trộn; trung bình 40, tổng bình phương lệch 5000.
    d = describe([40.0, 10.0, 100.0, 20.0, 30.0])
    for name, want in (("runs", 5), ("median", 30), ("min", 10), ("max", 100), ("q1", 20),
                       ("q3", 40), ("iqr", 20), ("std", (5000 / 4) ** 0.5)):
        check(name, d[name], want)
    # Số phần tử chẵn, tứ phân vị phải nội suy.
    d = describe([1.0, 2.0, 3.0, 4.0])
    for name, want in (("median", 2.5), ("q1", 1.75), ("q3", 3.25), ("iqr", 1.5)):
        check(f"{name} (n chẵn)", d[name], want)
    check("std (1 lần chạy)", describe([5.0])["std"], 0)

    def make(algo, seg, sched, thr, times, n=100):
        return [{"algo": algo, "N": n, "segment": seg, "schedule": sched, "threads": thr,
                 "run": str(i), "t_init": 0.0, "t_compute": t, "t_total": t, "count": "25"}
                for i, t in enumerate(times, 1)]

    rows = (make("s0", 0, "-", 1, [16.0, 15.0, 90.0])       # median 16
            + make("s1", 32768, "-", 1, [8.0, 7.0, 9.0])    # median 8 (baseline)
            + make("s1", 8192, "-", 1, [10.0, 10.0, 10.0])  # không phải baseline
            + make("s0", 0, "-", 1, [64.0], n=200)          # N khác, không được lẫn
            + make("s1", 32768, "-", 1, [32.0], n=200)
            + make("p1", 0, "-", 2, [10.0, 10.0, 10.0])
            + make("p2", 32768, "static", 4, [2.5, 2.0, 2.5]))
    by = {(r["algo"], r["N"], r["segment"]): r for r in summarize(rows)}
    p1, p2 = by["p1", 100, 0], by["p2", 100, 32768]
    check("p1 baseline", p1["baseline"], "s0")
    check("p1 speedup", p1["speedup"], 1.6)
    check("p1 efficiency", p1["efficiency"], 0.8)
    check("p1 speedup_vs_s1", p1["speedup_vs_s1"], None)
    check("p2 baseline", p2["baseline"], "s1(segment=32768)")
    check("p2 speedup", p2["speedup"], 3.2)
    check("p2 efficiency", p2["efficiency"], 0.8)
    check("p2 speedup_vs_s0", p2["speedup_vs_s0"], 6.4)

    dot = make("d0", 0, "-", 1, [6.0, 6.0]) + make("d1", 0, "static", 2, [4.0, 4.0])
    d1 = next(r for r in summarize(dot, is_sieve=False) if r["algo"] == "d1")
    check("dot speedup", d1["speedup"], 1.5)
    check("dot efficiency", d1["efficiency"], 0.75)
    print("Self-test: tất cả đều đúng.")


def main():
    for stream in (sys.stdout, sys.stderr):
        stream.reconfigure(encoding="utf-8")
    ap = argparse.ArgumentParser(description="Tổng hợp CSV đo thô (Sieve hoặc Dot).")
    ap.add_argument("raw", nargs="?", type=Path, help="CSV thô (mặc định: file Sieve mới nhất)")
    ap.add_argument("-o", "--output", type=Path, help="file CSV tổng hợp")
    ap.add_argument("--baseline-segment", type=int,
                    help="segment (byte) của bản s1 làm baseline (mặc định: tự nhận diện)")
    ap.add_argument("--self-test", action="store_true", help="kiểm tra công thức rồi thoát")
    args = ap.parse_args()
    if args.self_test:
        self_test()
        return
    try:
        raw = args.raw or newest_raw()
        rows, is_sieve = read_raw(raw)
        summary = summarize(rows, is_sieve, args.baseline_segment)
    except (OSError, ValueError) as e:
        sys.exit(f"Lỗi: {e}")
    name = re.sub(r"_\d{8}_\d{6}$", "", raw.stem)
    out = args.output or SUMMARY_DIR / f"{name}_summary.csv"
    if out.resolve() == raw.resolve():
        sys.exit("Lỗi: file kết quả trùng với file dữ liệu gốc")
    write_summary(summary, out)
    print(f"Đọc  {raw}: {len(rows)} dòng")
    print(f"Ghi  {out}: {len(summary)} cấu hình")


if __name__ == "__main__":
    main()
