import json
import sys
from pathlib import Path
from typing import Final, TypedDict

from matplotlib import pyplot as plt
from matplotlib.axes import Axes
from matplotlib.ticker import EngFormatter, LogLocator

DEFAULT_REPORT_DIR: Final = Path(__file__).with_name("report")
METRICS: Final[dict[str, str]] = {
    "comparison_count": "Comparisons",
    "copy_count": "Copies",
}
# Display name, line color and marker of each algorithm written by main.cpp.
ALGORITHM_STYLES: Final[dict[str, tuple[str, str, str]]] = {
    "bubble": ("Bubble sort", "#00e5ff", "o"),
    "shell": ("Shell sort", "#ffbd00", "s"),
    "quick": ("Quicksort", "#ff5fa2", "^"),
}
DARK_THEME: Final[dict[str, str | float]] = {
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


class Measurement(TypedDict):
    """One line of the report: a mean over trials or a single trial."""

    size: int
    algorithm: str
    input_order: str
    samples: int
    comparison_count: float
    copy_count: float


def load_measurements(report: Path) -> list[Measurement]:
    """Read ``results.jsonl`` from the ``report`` directory."""
    text = (report / "results.jsonl").read_text(encoding="utf-8")
    return [json.loads(line) for line in text.splitlines()]


def plot_algorithms(axis: Axes, data: list[Measurement], metric: str) -> None:
    """Draw one line per algorithm on ``axis``.

    Args:
        axis: Axes to draw on.
        data: Measurements of a single input order.
        metric: Field of ``Measurement`` to plot.
    """
    algorithms = dict.fromkeys(row["algorithm"] for row in data)
    for algorithm in algorithms:
        name, color, marker = ALGORITHM_STYLES[algorithm]
        series = sorted(
            (row for row in data if row["algorithm"] == algorithm),
            key=lambda row: row["size"],
        )
        axis.plot(
            [row["size"] for row in series],
            [row[metric] for row in series],
            label=name,
            color=color,
            marker=marker,
            linewidth=2.5,
        )


def draw_order(report: Path, rows: list[Measurement], order: str) -> None:
    """Save the figure for one input order.

    Args:
        report: Directory with ``results.jsonl`` and the output images.
        rows: All measurements of the experiment.
        order: Value of the ``input_order`` field to draw.
    """
    data = [row for row in rows if row["input_order"] == order]
    figure, axes = plt.subplots(1, 2, figsize=(11, 4), layout="constrained")
    samples = data[0]["samples"]
    title = f"{order.capitalize()} inputs"
    if samples > 1:
        title += f" (mean of {samples} trials)"
    figure.suptitle(title, fontweight="bold")

    for axis, (metric, label) in zip(axes, METRICS.items(), strict=True):
        plot_algorithms(axis, data, metric)
        axis.set(xlabel="Input size", ylabel=label, xscale="log", yscale="log")
        axis.xaxis.set_major_locator(LogLocator(subs=(1, 2, 5)))
        axis.xaxis.set_major_formatter(EngFormatter(sep=""))
        axis.grid(alpha=0.2)
        axis.legend()

    figure.savefig(report / f"{order}.png", dpi=300, bbox_inches="tight")
    plt.close(figure)


def plot_results(report: Path) -> None:
    """Save one figure per input order found in the ``report`` directory."""
    plt.switch_backend("Agg")
    rows = load_measurements(report)
    with plt.style.context("dark_background"):
        plt.rcParams.update(DARK_THEME)
        for order in dict.fromkeys(row["input_order"] for row in rows):
            draw_order(report, rows, order)


def main() -> None:
    """Plot the report directory given as the first command line argument."""
    report_dir = Path(sys.argv[1]) if len(sys.argv) > 1 else DEFAULT_REPORT_DIR
    plot_results(report_dir)


if __name__ == "__main__":
    main()
