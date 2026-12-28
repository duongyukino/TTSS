"""Vẽ hai biểu đồ cho phần Tích vô hướng của hai vector."""
import csv
from pathlib import Path

import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
from matplotlib.ticker import MultipleLocator


ROOT = Path(__file__).resolve().parent.parent
SUMMARY = ROOT / "results" / "summary" / "dot_mac-m4_summary.csv"
OUT_DIR = ROOT / "report" / "figures"

INK = "#191919"
GRID = "#e4e4e4"
BLUE = "#257de0"
ORANGE = "#f47230"
AQUA = "#00b894"
PURPLE = "#7a4eb3"

plt.rcParams.update({
    "font.family": "DejaVu Sans",
    "font.size": 11,
    "axes.titlesize": 12,
    "axes.labelsize": 11,
    "text.color": INK,
    "axes.labelcolor": INK,
    "axes.edgecolor": "#b0b0b0",
    "xtick.color": "#666666",
    "ytick.color": "#666666",
    "axes.spines.top": False,
    "axes.spines.right": False,
    "axes.grid": True,
    "axes.grid.axis": "y",
    "grid.color": GRID,
    "grid.linewidth": 0.8,
    "axes.axisbelow": True,
    "pdf.fonttype": 42,
})


def read_summary():
    with open(SUMMARY, newline="", encoding="utf-8") as f:
        return list(csv.DictReader(f))


def save(fig, name):
    OUT_DIR.mkdir(parents=True, exist_ok=True)
    for ext in ("pdf", "png"):
        path = OUT_DIR / f"{name}.{ext}"
        fig.savefig(path, dpi=300, bbox_inches="tight", facecolor="white")
        print(f"Ghi {path}")
    plt.close(fig)


def get(rows, algo, threads):
    return next(r for r in rows if r["algo"] == algo and int(r["threads"]) == threads)


def ms(r):
    return float(r["median"]) * 1000


def err(r):
    return [
        ms(r) - float(r["min"]) * 1000,
        float(r["max"]) * 1000 - ms(r),
    ]


def plot_d2(rows):
    threads = (1, 2, 4, 8)
    fig, ax = plt.subplots(figsize=(8, 4.8), layout="constrained")
    for algo, color, marker, label, label_offset in (
        ("d2", ORANGE, "o", "Không padding", 11),
        ("d2pad", BLUE, "s", "Có padding", -15),
    ):
        values = [get(rows, algo, t) for t in threads]
        y = [ms(r) for r in values]
        yerr = [[e[0] for e in (err(r) for r in values)],
                [e[1] for e in (err(r) for r in values)]]
        ax.errorbar(threads, y, yerr=yerr, color=color, marker=marker,
                    markersize=7, linewidth=2, capsize=5, label=label)
        for t, v in zip(threads, y):
            ax.annotate(f"{v:.1f}", (t, v), xytext=(0, label_offset),
                        textcoords="offset points", ha="center", fontsize=8)
    ax.set_xticks(threads)
    ax.set_xlabel("Số thread")
    ax.set_ylabel("Thời gian (ms)")
    ax.set_title("D2: ảnh hưởng của padding, N = 5 x 10^7")
    ax.legend(frameon=False)
    save(fig, "dot_d2_threads")


def plot_speedup(rows):
    threads = (1, 2, 4, 8)
    fig, ax = plt.subplots(figsize=(8, 4.8), layout="constrained")
    ax.plot(threads, threads, color="#777777", linestyle="--",
            linewidth=1.5, label="Lý tưởng")
    for algo, color, marker, linestyle, linewidth, label in (
        ("d1", BLUE, "o", "-", 3.0, "D1 reduction"),
        ("d3:static", ORANGE, "s", "--", 2.2, "D3 static"),
        ("d3:dynamic:4096", AQUA, "^", "-.", 2.2, "D3 dynamic, chunk 4096"),
        ("d3:dynamic:4096:simd", PURPLE, "D", "-", 2.2, "D3 dynamic, SIMD"),
    ):
        values = [float(get(rows, algo, t)["speedup"]) for t in threads]
        ax.plot(threads, values, color=color, marker=marker,
                linestyle=linestyle, linewidth=linewidth, markersize=8,
                markeredgecolor="white", markeredgewidth=0.7, label=label)
    ax.set_xticks(threads)
    ax.yaxis.set_major_locator(MultipleLocator(0.5))
    ax.set_xlabel("Số thread")
    ax.set_ylabel("Speedup so với D0")
    ax.set_title("Speedup của D1 và D3, N = 5 x 10^7")
    ax.set_ylim(bottom=0, top=5.5)
    ax.legend(frameon=True, facecolor="white", edgecolor="none")
    save(fig, "dot_speedup")


def main():
    rows = read_summary()
    plot_d2(rows)
    plot_speedup(rows)


if __name__ == "__main__":
    main()
