"""Vẽ 4 biểu đồ bài Sàng từ CSV tổng hợp của analyze.py (Issue #18, #19).

Cách dùng:
    python scripts/analyze.py && python scripts/plot.py
    python scripts/plot.py results/summary/sieve_win-i5_summary.csv

Kết quả trong results/figures/: seq_vs_seg, segment_sweep, speedup, schedule (.pdf + .png).
Mọi điểm là median của t_total; thanh sai số là min-max của các lần chạy.
"""
import argparse
import csv
import sys
from pathlib import Path

import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
from matplotlib.ticker import FuncFormatter, NullFormatter, NullLocator

ROOT = Path(__file__).resolve().parent.parent
DEFAULT_SUMMARY = ROOT / "results" / "summary" / "sieve_win-i5_summary.csv"
FIG_DIR = ROOT / "results" / "figures"

# Thông số phần cứng của máy đo, lấy từ docs/environment.md (cache tính trên mỗi nhân).
CPU = "i5-1135G7"
L1D = 48 * 1024
L2 = 1280 * 1024
CORES = 4

SEG = 32768                       # DEFAULT_SEG trong run_sieve.sh
THREADS = (1, 2, 4, 8)
BLUE, ORANGE, AQUA, YELLOW = "#257de0", "#f47230", "#00b894", "#f2a600"
INK, MUTED, GRID = "#191919", "#666666", "#e4e4e4"

plt.rcParams.update({
    "font.family": "DejaVu Sans", "font.size": 11,
    "axes.titlesize": 12, "axes.labelsize": 11, "legend.fontsize": 10,
    "text.color": INK, "axes.labelcolor": INK, "axes.edgecolor": "#b0b0b0",
    "xtick.color": MUTED, "ytick.color": MUTED,
    "axes.spines.top": False, "axes.spines.right": False,
    "axes.grid": True, "axes.grid.axis": "y", "grid.color": GRID, "grid.linewidth": 0.8,
    "axes.axisbelow": True, "legend.frameon": False,
    "lines.linewidth": 2, "lines.markersize": 7,
    "pdf.fonttype": 42,           # nhúng font TrueType để chữ trong PDF chọn/tìm được
})


class Summary:
    """Tra cứu bảng tổng hợp theo cấu hình."""

    def __init__(self, path):
        with open(path, newline="", encoding="utf-8") as f:
            self.rows = {(r["algo"], int(r["N"]), int(r["segment"]), r["schedule"],
                          int(r["threads"])): r for r in csv.DictReader(f)}

    def get(self, algo, n, segment, schedule, threads):
        key = (algo, n, segment, schedule, threads)
        if key not in self.rows:
            raise ValueError(f"CSV tổng hợp thiếu cấu hình {key}")
        return self.rows[key]

    def sizes(self, algo):
        return sorted({k[1] for k in self.rows if k[0] == algo})

    def segments(self, algo, n, threads):
        return sorted({k[2] for k in self.rows if (k[0], k[1], k[4]) == (algo, n, threads)})


def ms(row, name="median"):
    return float(row[name]) * 1000


def errors(rows):
    """Khoảng cách từ median xuống min và lên max, theo ms."""
    return [[ms(r) - ms(r, "min") for r in rows], [ms(r, "max") - ms(r) for r in rows]]


def num(value, digits=3):
    """Số gọn với `digits` chữ số có nghĩa, không dùng dạng mũ."""
    decimals = 0
    while decimals < 3 and value * 10 ** decimals < 10 ** (digits - 1):
        decimals += 1
    return f"{value:.{decimals}f}"


def n_label(n):
    exp = len(str(n)) - 1
    lead = n / 10 ** exp
    return f"$10^{{{exp}}}$" if lead == 1 else f"${lead:g}\\times10^{{{exp}}}$"


def seg_label(b):
    return f"{b // 2**20} MiB" if b >= 2**20 else f"{b // 1024} KiB"


def log_ms_axis(ax):
    ax.set_yscale("log")
    ax.yaxis.set_major_formatter(FuncFormatter(lambda v, _: f"{v:g}"))
    ax.yaxis.set_minor_formatter(NullFormatter())


def save(fig, name, outdir):
    for ext in ("pdf", "png"):
        path = outdir / f"{name}.{ext}"
        fig.savefig(path, dpi=300, bbox_inches="tight", facecolor="white")
        print(f"Ghi  {path}")
    plt.close(fig)


def plot_seq_vs_seg(data, outdir):
    sizes = data.sizes("s0")
    s0 = [data.get("s0", n, 0, "-", 1) for n in sizes]
    s1 = [data.get("s1", n, SEG, "-", 1) for n in sizes]
    x = range(len(sizes))

    fig, ax = plt.subplots(figsize=(8, 4.8), layout="constrained")
    for i, a, b in zip(x, s0, s1):
        ax.plot([i, i], [ms(b), ms(a)], color="#b0b0b0", lw=1.2, ls=":", zorder=1)
        ax.annotate(f"nhanh hơn {float(b['speedup_vs_s0']):.1f}×",
                    (i, (ms(a) * ms(b)) ** 0.5), xytext=(8, 0), textcoords="offset points",
                    va="center", fontweight="bold")
    for rows, color, marker, label, dy in (
            (s0, BLUE, "o", "s0: sàng cơ bản (cả mảng)", 11),
            (s1, ORANGE, "s", f"s1: sàng phân đoạn (segment {seg_label(SEG)})", -18)):
        y = [ms(r) for r in rows]
        ax.errorbar(x, y, yerr=errors(rows), color=color, marker=marker, ls="none",
                    markersize=6, capsize=7, label=label)
        for i, v in zip(x, y):
            ax.annotate(f"{num(v)} ms", (i, v), xytext=(0, dy), textcoords="offset points",
                        ha="center")
    log_ms_axis(ax)
    ax.set_xlim(-0.4, len(sizes) - 0.2)
    ax.set_ylim(min(ms(r) for r in s1) / 2.2, max(ms(r) for r in s0) * 2.2)
    ax.set_xticks(list(x), [f"N = {n_label(n)}" for n in sizes])
    ax.set_ylabel("Thời gian (ms, thang log)")
    ax.set_title("Sàng cơ bản và sàng phân đoạn, 1 thread (median, thanh min–max)")
    ax.legend(loc="upper left", frameon=True, facecolor="white", edgecolor="none", framealpha=1)
    save(fig, "seq_vs_seg", outdir)


def plot_segment_sweep(data, outdir):
    fig, ax = plt.subplots(figsize=(10, 5.4), layout="constrained")
    n_small, n_big = 10**8, 5 * 10**8
    segments = data.segments("s1", n_small, 1)
    for algo, n, sched, thr, color, marker in (
            ("s1", n_small, "-", 1, BLUE, "o"),
            ("p2", n_small, "static", 4, ORANGE, "s"),
            ("p2", n_big, "static", 4, AQUA, "^")):
        rows = [data.get(algo, n, s, sched, thr) for s in segments]
        ax.errorbar(segments, [ms(r) for r in rows], yerr=errors(rows), color=color,
                    marker=marker, markersize=5, capsize=4, elinewidth=1.2,
                    label=f"{algo}, {thr} thread, N = {n_label(n)}")
        best = min(rows, key=ms)
        ax.plot(int(best["segment"]), ms(best), marker="o", ms=15, mfc="none", mec=INK,
                mew=1.3, ls="none", zorder=5)
    ax.plot([], [], marker="o", ms=11, mfc="none", mec=INK, mew=1.3, ls="none",
            label="median nhỏ nhất của mỗi đường")
    ax.set_xscale("log", base=2)
    log_ms_axis(ax)
    top = ax.get_ylim()[1] * 1.6
    ax.set_ylim(top=top)
    for size, text in ((L1D, "L1d = 48 KB"), (L2, "L2 = 1.25 MB")):
        ax.axvline(size, color=INK, ls="--", lw=1.2, zorder=1)
        ax.annotate(text, (size, top), xytext=(5, -4), textcoords="offset points", va="top",
                    fontweight="bold")
    # 48 KiB nằm sát 32 và 64 KiB trên trục log nên chỉ ghi nhãn các lũy thừa của 2.
    ticks = [s for s in segments if s & (s - 1) == 0]
    ax.set_xticks(ticks, [seg_label(s) for s in ticks], rotation=30, ha="right")
    ax.xaxis.set_minor_locator(NullLocator())
    ax.set_xlabel("Kích thước segment (thang log2)")
    ax.set_ylabel("Thời gian (ms, thang log)")
    ax.set_title(f"Ảnh hưởng của kích thước segment trên {CPU} (median, thanh min–max)")
    ax.legend(loc="upper center", bbox_to_anchor=(0.5, -0.2), ncols=2)
    save(fig, "segment_sweep", outdir)


def plot_speedup(data, outdir):
    """Hai khung; trong mỗi khung mỗi cỡ N là một cụm 1-2-4-8 thread."""
    methods = (("p1", 0, "-", BLUE, "o", "p1 (so với s0)"),
               ("p2", SEG, "static", ORANGE, "s", "p2 static (so với s1)"),
               ("p3", SEG, "dynamic:4", AQUA, "^", "p3 dynamic:4 (so với s1)"),
               ("p3", SEG, "guided", YELLOW, "D", "p3 guided (so với s1)"))
    sizes = data.sizes("p1")
    step = len(THREADS) + 0.6
    fig, axes = plt.subplots(1, 2, figsize=(13, 5.4), layout="constrained")
    for ax, column, title in zip(axes, ("speedup", "efficiency"),
                                 ("Speedup", "Efficiency = speedup / số thread")):
        top = 0.0
        for g, n in enumerate(sizes):
            xs = [g * step + i for i in range(len(THREADS))]
            first = g == 0
            ideal = THREADS if column == "speedup" else [1] * len(THREADS)
            ax.plot(xs, ideal, color=MUTED, ls="--", lw=1.3, zorder=1,
                    label="Lý tưởng" if first else None)
            ht = [x for x, t in zip(xs, THREADS) if t > CORES]
            ax.axvspan(ht[0] - 0.5, ht[-1] + 0.35, color="#efefef", zorder=0, lw=0,
                       label=f"Vượt {CORES} nhân vật lý (Hyper-Threading)" if first else None)
            for algo, seg, sched, color, marker, label in methods:
                ys = [float(data.get(algo, n, seg, sched, t)[column]) for t in THREADS]
                top = max(top, max(ys))
                ax.plot(xs, ys, color=color, marker=marker, markersize=6, lw=1.8,
                        markeredgecolor="white", markeredgewidth=0.7,
                        label=label if first else None)
            ax.annotate(f"N = {n_label(n)}", (xs[0] + 1.1, 1), xycoords=("data", "axes fraction"),
                        xytext=(0, -4), textcoords="offset points", ha="center", va="top")
        ax.set_xticks([g * step + i for g in range(len(sizes)) for i in range(len(THREADS))],
                      [str(t) for _ in sizes for t in THREADS])
        ax.set_xlabel("Số thread")
        ax.set_title(title)
        ax.set_ylim(0, max(9.0 if column == "speedup" else 1.5, top * 1.15))
    axes[0].set_ylabel("Speedup (lần)")
    axes[1].set_ylabel("Efficiency")
    handles, labels = axes[0].get_legend_handles_labels()
    order = sorted(range(len(labels)), key=lambda i: not labels[i].startswith("p"))
    fig.legend([handles[i] for i in order], [labels[i] for i in order],
               loc="outside lower center", ncols=3)
    save(fig, "speedup", outdir)


def plot_schedule(data, outdir):
    schedules = ("static", "dynamic:1", "dynamic:4", "dynamic:16", "guided")
    width = 0.38
    fig, axes = plt.subplots(1, 2, figsize=(13, 5), layout="constrained")
    for ax, n in zip(axes, (10**8, 5 * 10**8)):
        top = 0
        for k, (thr, color) in enumerate(((4, BLUE), (8, ORANGE))):
            rows = [data.get("p2" if s == "static" else "p3", n, SEG, s, thr) for s in schedules]
            xs = [i + (k - 0.5) * (width + 0.03) for i in range(len(schedules))]
            ax.bar(xs, [ms(r) for r in rows], width, color=color, yerr=errors(rows),
                   error_kw={"ecolor": INK, "elinewidth": 1.1, "capsize": 3},
                   label=f"{thr} thread")
            for x, r in zip(xs, rows):
                ax.annotate(num(ms(r)), (x, ms(r, "max")), xytext=(0, 4),
                            textcoords="offset points", ha="center", fontsize=9.5)
                top = max(top, ms(r, "max"))
        ax.set_ylim(0, top * 1.12)
        ax.set_xticks(range(len(schedules)),
                      ["static\n(p2)"] + [f"{s}\n(p3)" for s in schedules[1:]])
        ax.set_title(f"N = {n_label(n)}")
        ax.set_ylabel("Thời gian (ms)")
    fig.suptitle(f"So sánh lịch OpenMP, segment {seg_label(SEG)} "
                 "(số ghi là median, thanh min–max)", fontsize=12)
    handles, labels = axes[0].get_legend_handles_labels()
    fig.legend(handles, labels, loc="outside lower center", ncols=2)
    save(fig, "schedule", outdir)


def main():
    for stream in (sys.stdout, sys.stderr):
        stream.reconfigure(encoding="utf-8")
    ap = argparse.ArgumentParser(description="Vẽ biểu đồ bài Sàng từ CSV tổng hợp.")
    ap.add_argument("summary", nargs="?", type=Path, default=DEFAULT_SUMMARY)
    ap.add_argument("--outdir", type=Path, default=FIG_DIR)
    args = ap.parse_args()
    try:
        data = Summary(args.summary)
        args.outdir.mkdir(parents=True, exist_ok=True)
        for draw in (plot_seq_vs_seg, plot_segment_sweep, plot_speedup, plot_schedule):
            draw(data, args.outdir)
    except (OSError, ValueError) as e:
        sys.exit(f"Lỗi: {e}")


if __name__ == "__main__":
    main()
