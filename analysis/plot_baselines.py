"""Summarise and plot the -O0 to -O3 baseline timings.

Reads  results/baselines/baselines.csv
Writes results/baselines/summary.csv and results/baselines/baselines.png
"""
from pathlib import Path

import matplotlib
import matplotlib.pyplot as plt
import pandas as pd

matplotlib.use("Agg")  # write image files, no window needed

RESULTS = Path("results/baselines")
LEVELS = ["O0", "O1", "O2", "O3"]
COLOURS = ["#86b6ef", "#3987e5", "#1c5cab", "#104281"]  # one hue, light -> dark = more optimisation
INK, MUTED, GRID = "#0b0b0b", "#52514e", "#e4e3df"
BAR_WIDTH = 0.2


def summarise(df: pd.DataFrame) -> pd.DataFrame:
    """Median, spread and speed-up over -O0 for each benchmark and level."""
    s = (df.groupby(["benchmark", "level"])["seconds"]
           .agg(median="median", mean="mean", std="std")
           .reset_index())
    s["cv_percent"] = 100 * s["std"] / s["mean"]   # run-to-run noise
    o0 = s[s["level"] == "O0"].set_index("benchmark")["median"]
    s["speedup_vs_O0"] = s["benchmark"].map(o0) / s["median"]
    return s


def speedup_table(summary: pd.DataFrame) -> pd.DataFrame:
    """One row per benchmark, one column per level, sorted by -O3 speed-up."""
    table = summary.pivot(index="benchmark", columns="level", values="speedup_vs_O0")
    return table[LEVELS].sort_values("O3")


def draw_bars(ax: plt.Axes, table: pd.DataFrame) -> None:
    """One group of bars per benchmark, one bar per optimisation level."""
    for i, (level, colour) in enumerate(zip(LEVELS, COLOURS)):
        x = [j + (i - 1.5) * BAR_WIDTH for j in range(len(table))]
        ax.bar(x, table[level], width=BAR_WIDTH - 0.02, color=colour,
               label=f"-{level}", zorder=2)


def label_o3_bars(ax: plt.Axes, table: pd.DataFrame) -> None:
    """Write the speed-up above each -O3 bar only, to avoid clutter."""
    for j, value in enumerate(table["O3"]):
        ax.annotate(f"{value:.1f}x", (j + 1.5 * BAR_WIDTH, value), xytext=(0, 3),
                    textcoords="offset points", ha="center", fontsize=8, color=MUTED)


def style_axes(ax: plt.Axes, table: pd.DataFrame) -> None:
    """Titles, labels, legend and a quiet grid."""
    ax.set_xticks(range(len(table)), table.index, color=INK)
    ax.set_ylabel("Speed-up over -O0 (higher is faster)", color=MUTED)
    ax.set_title("PolyBench kernels: speed-up from gcc optimisation levels",
                 color=INK, loc="left", pad=32)
    ax.axhline(1, color=MUTED, linewidth=1, zorder=1)
    ax.yaxis.grid(True, color=GRID, zorder=0)
    for side in ("top", "right"):
        ax.spines[side].set_visible(False)
    ax.legend(frameon=False, ncols=4, loc="lower left", bbox_to_anchor=(0, 1.0))


def plot(summary: pd.DataFrame, path: Path) -> None:
    """Draw the speed-up chart and save it as an image."""
    table = speedup_table(summary)
    fig, ax = plt.subplots(figsize=(10, 5.5))
    draw_bars(ax, table)
    label_o3_bars(ax, table)
    style_axes(ax, table)
    fig.tight_layout()
    fig.savefig(path, dpi=200)


def main() -> None:
    df = pd.read_csv(RESULTS / "baselines.csv")
    summary = summarise(df)
    summary.to_csv(RESULTS / "summary.csv", index=False)

    print(summary.round(3).to_string(index=False))

    medians = summary.pivot(index="benchmark", columns="level", values="median")
    print("\n-O3 compared with -O2 (above 1.00 means -O3 is faster):")
    print((medians["O2"] / medians["O3"]).round(3).to_string())

    plot(summary, RESULTS / "baselines.png")
    print(f"\nChart saved to {RESULTS / 'baselines.png'}")


if __name__ == "__main__":
    main()