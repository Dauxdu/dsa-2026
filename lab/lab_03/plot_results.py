import json
import sys
from pathlib import Path
from typing import Final, TypedDict

from matplotlib import pyplot as plt
from matplotlib.axes import Axes
from matplotlib.ticker import FuncFormatter, LogLocator

DEFAULT_REPORT_DIR: Final = Path(__file__).with_name("report")

METRICS: Final[dict[str, str]] = {
    "comparison_count": "Количество сравнений",
    "copy_count": "Количество копирований",
}

ORDER_NAMES: Final[dict[str, str]] = {
    "random": "Случайный порядок элементов",
    "ascending": "Отсортированные по возрастанию",
    "descending": "Отсортированные по убыванию",
}

ALGORITHM_STYLES: Final[dict[str, tuple[str, str, str]]] = {
    "bubble": ("Пузырьком (цикл. список)", "#00e5ff", "o"),
    "shell": ("Сортировка Шелла", "#ffbd00", "s"),
    "quick": ("Быстрая сортировка", "#ff5fa2", "^"),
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
}


def format_number(value: float, _pos: int | None = None) -> str:
    """Форматирует большие числа в читаемый вид (тыс., млн, млрд)."""
    if value == 0:
        return "0"
    abs_val = abs(value)
    if abs_val >= 1_000_000_000:
        num = f"{value / 1_000_000_000:.2f}".rstrip("0").rstrip(".")
        return f"{num} млрд"
    if abs_val >= 1_000_000:
        num = f"{value / 1_000_000:.1f}".rstrip("0").rstrip(".")
        return f"{num} млн"
    if abs_val >= 1_000:
        num = f"{value / 1_000:.1f}".rstrip("0").rstrip(".")
        return f"{num} тыс."
    return f"{value:.0f}"


HUMAN_FORMATTER: Final = FuncFormatter(format_number)


class Measurement(TypedDict):
    """Одна строка отчёта: среднее по замерам или одиночный прогон."""

    size: int
    algorithm: str
    input_order: str
    samples: int
    comparison_count: float
    copy_count: float


def load_measurements(report: Path) -> list[Measurement]:
    """Читает ``results.jsonl`` из директории ``report``."""
    text = (report / "results.jsonl").read_text(encoding="utf-8")
    return [json.loads(line) for line in text.splitlines() if line.strip()]


def plot_algorithms(
    axis: Axes, data: list[Measurement], metric: str, annotate_ends: bool = True
) -> None:
    """Рисует графики алгоритмов и раздвигает близкие подписи в конце."""
    algorithms = list(dict.fromkeys(row["algorithm"] for row in data))
    end_points: list[tuple[str, str, int, float]] = []

    for algorithm in algorithms:
        name, color, marker = ALGORITHM_STYLES[algorithm]
        series = sorted(
            (row for row in data if row["algorithm"] == algorithm),
            key=lambda row: row["size"],
        )
        sizes = [row["size"] for row in series]
        values = [row[metric] for row in series]

        axis.plot(
            sizes,
            values,
            label=name,
            color=color,
            marker=marker,
            markersize=5,
            markevery=[0, 4, 9, 10, 11],
            linewidth=2.2,
            alpha=0.9,
        )

        if sizes:
            end_points.append((algorithm, color, sizes[-1], values[-1]))

    if not annotate_ends or not end_points:
        return

    end_points.sort(key=lambda item: item[3])
    y_min, y_max = axis.get_ylim()
    is_log = axis.get_yscale() == "log"

    offsets_pt: dict[str, float] = {item[0]: 0.0 for item in end_points}
    for i in range(1, len(end_points)):
        prev_alg, _, _, prev_y = end_points[i - 1]
        curr_alg, _, _, curr_y = end_points[i]

        if is_log:
            too_close = (curr_y / max(prev_y, 1e-9)) < 1.8
        else:
            span = max(y_max - y_min, 1e-9)
            too_close = ((curr_y - prev_y) / span) < 0.08

        if too_close:
            offsets_pt[prev_alg] -= 6.5
            offsets_pt[curr_alg] += 6.5

    for alg, color, last_x, last_y in end_points:
        axis.annotate(
            format_number(last_y),
            xy=(last_x, last_y),
            xytext=(7, offsets_pt[alg]),
            textcoords="offset points",
            color=color,
            fontsize=8.5,
            fontweight="bold",
            va="center",
        )


def style_axis(axis: Axes, ylabel: str, is_log: bool) -> None:
    """Настраивает сетку, шкалы и русскоязычное форматирование осей."""
    axis.set_ylabel(ylabel, fontsize=10)
    axis.xaxis.set_major_formatter(HUMAN_FORMATTER)
    axis.yaxis.set_major_formatter(HUMAN_FORMATTER)

    if is_log:
        axis.set_xscale("log")
        axis.set_yscale("log")
        axis.xaxis.set_major_locator(LogLocator(subs=(1, 2, 5)))
        axis.yaxis.set_major_locator(LogLocator(base=10.0))
        axis.set_xlabel("Размер массива (лог. шкала)", fontsize=9.5)
        axis.set_title("Детальный масштаб (Log-Log)", fontsize=10, color="#8b949e")
    else:
        axis.set_xticks([1000, 10000, 25000, 50000])
        axis.set_xlabel("Размер массива (лин. шкала)", fontsize=9.5)
        axis.set_title("Реальный рост (Linear)", fontsize=10, color="#8b949e")

    xmin, xmax = axis.get_xlim()
    axis.set_xlim(xmin, xmax * (1.65 if is_log else 1.25))

    axis.grid(True, which="major", linestyle="-", linewidth=0.6, alpha=0.25)
    if is_log:
        axis.grid(True, which="minor", linestyle=":", linewidth=0.4, alpha=0.12)

    axis.spines["top"].set_visible(False)
    axis.spines["right"].set_visible(False)


def draw_order(report: Path, rows: list[Measurement], order: str) -> None:
    """Сохраняет сравнительный график 2x2 для одного типа входных данных."""
    data = [row for row in rows if row["input_order"] == order]
    figure, axes = plt.subplots(2, 2, figsize=(13.5, 8.2), layout="constrained")

    samples = data[0]["samples"]
    title = ORDER_NAMES.get(order, order.capitalize())
    if samples > 1:
        title += f" (среднее по {samples} запускам)"
    figure.suptitle(title, fontsize=14, fontweight="bold", y=1.02)

    for col, (metric, label) in enumerate(METRICS.items()):
        ax_lin = axes[0, col]
        plot_algorithms(ax_lin, data, metric, annotate_ends=True)
        style_axis(ax_lin, label, is_log=False)
        if col == 0:
            ax_lin.legend(
                loc="upper left", frameon=True, facecolor="#0d1117", edgecolor="#30363d"
            )

        ax_log = axes[1, col]
        plot_algorithms(ax_log, data, metric, annotate_ends=True)
        style_axis(ax_log, label, is_log=True)

    figure.savefig(report / f"{order}.png", dpi=300, bbox_inches="tight")
    plt.close(figure)


def plot_results(report: Path) -> None:
    """Генерирует графики для всех типов входных данных из ``results.jsonl``."""
    plt.switch_backend("Agg")
    rows = load_measurements(report)
    with plt.style.context("dark_background"):
        plt.rcParams.update(DARK_THEME)
        for order in dict.fromkeys(row["input_order"] for row in rows):
            draw_order(report, rows, order)


def main() -> None:
    """Точка входа: принимает путь к папке с отчётом первым аргументом."""
    report_dir = Path(sys.argv[1]) if len(sys.argv) > 1 else DEFAULT_REPORT_DIR
    plot_results(report_dir)


if __name__ == "__main__":
    main()
