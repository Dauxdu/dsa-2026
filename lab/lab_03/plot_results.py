import json
import sys
from pathlib import Path

from matplotlib import pyplot as plt
from matplotlib.ticker import EngFormatter, LogLocator

ALGORITHMS = {
    "bubble": ("Bubble sort", "#00e5ff", "o"),
    "shell": ("Shell sort", "#ffbd00", "s"),
    "quick": ("Quicksort", "#ff5fa2", "^"),
}
METRICS = {"comparison_count": "Comparisons", "copy_count": "Copies"}

plt.rcParams.update(
    {
        "figure.facecolor": "#0d1117",
        "savefig.facecolor": "#0d1117",
        "axes.facecolor": "#161b22",
        "axes.edgecolor": "#30363d",
        "axes.labelcolor": "#c9d1d9",
        "axes.titlecolor": "#e6edf3",
        "text.color": "#c9d1d9",
        "xtick.color": "#c9d1d9",
        "ytick.color": "#c9d1d9",
        "grid.alpha": 0.3,
    }
)


def plot_results(report: Path) -> None:
    """Plot comparisons and copies for each input order."""
    plt.switch_backend("Agg")
    plt.style.use("dark_background")
    lines = (report / "results.jsonl").read_text(encoding="utf-8").splitlines()
    rows = [json.loads(line) for line in lines]

    for order in ("random", "ascending", "descending"):
        data = [row for row in rows if row["input_order"] == order]
        figure, axes = plt.subplots(1, 2, figsize=(11, 4), layout="constrained")
        title = f"{order.capitalize()} inputs"
        if order == "random":
            title += f" (mean of {data[0]['samples']} trials)"
        figure.suptitle(title, fontweight="bold")

        for axis, (metric, label) in zip(axes, METRICS.items()):
            for algorithm, (name, color, marker) in ALGORITHMS.items():
                series = sorted(
                    (row for row in data if row["algorithm"] == algorithm),
                    key=lambda row: row["size"],
                )
                sizes = [row["size"] for row in series]
                counts = [row[metric] for row in series]
                axis.plot(
                    sizes, counts, label=name, color=color, marker=marker, linewidth=2.5
                )
            axis.set(xlabel="Input size", ylabel=label, xscale="log", yscale="log")
            axis.xaxis.set_major_locator(LogLocator(subs=(1, 2, 5)))
            axis.xaxis.set_major_formatter(EngFormatter(sep=""))
            axis.grid(alpha=0.2)
            axis.legend()

        figure.savefig(report / f"{order}.png", dpi=300, bbox_inches="tight")
        plt.close(figure)


if __name__ == "__main__":
    report_dir = (
        Path(sys.argv[1]) if len(sys.argv) > 1 else Path(__file__).with_name("report")
    )
    plot_results(report_dir)
