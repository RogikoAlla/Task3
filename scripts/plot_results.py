from __future__ import annotations

import csv
from pathlib import Path

import matplotlib.pyplot as plt


ROOT = Path(__file__).resolve().parents[1]
RESULTS = ROOT / "results"
PLOTS = RESULTS / "plots"


# Читает CSV одной серии: время и критерий каждого прогона.
def read_series(series: int) -> list[tuple[float, float]]:
    path = RESULTS / f"series_{series}.csv"
    rows: list[tuple[float, float]] = []
    with path.open(newline="", encoding="ascii") as handle:
        reader = csv.DictReader(handle)
        for row in reader:
            rows.append((float(row["seconds"]), float(row["criterion"])))
    if len(rows) != 10:
        raise RuntimeError(f"{path} должен содержать 10 прогонов")
    return rows


# Считает стабильность, качество, время и строит три графика от i.
def main() -> None:
    xs = list(range(10))
    stability: list[float] = []
    quality: list[float] = []
    cost: list[float] = []

    summary_path = RESULTS / "summary.csv"
    with summary_path.open("w", newline="", encoding="ascii") as handle:
        writer = csv.writer(handle)
        writer.writerow(["i", "pmut", "stability", "quality", "max_seconds"])
        for series in xs:
            rows = read_series(series)
            criteria = [criterion for _, criterion in rows]
            seconds = [value for value, _ in rows]
            series_stability = max(criteria) - min(criteria)  # разброс критерия
            series_quality = min(criteria)                    # лучший критерий
            series_cost = max(seconds)                        # максимум времени
            pmut = 0.0004 * (1.5 ** series)
            stability.append(series_stability)
            quality.append(series_quality)
            cost.append(series_cost)
            writer.writerow(
                [
                    series,
                    f"{pmut:.8f}",
                    f"{series_stability:.0f}",
                    f"{series_quality:.0f}",
                    f"{series_cost:.3f}",
                ]
            )

    PLOTS.mkdir(parents=True, exist_ok=True)

    # Рисует один график и сохраняет его в файл.
    def save_plot(values: list[float], ylabel: str, title: str, filename: str) -> None:
        plt.figure(figsize=(8, 4.5))
        plt.plot(xs, values, marker="o")
        plt.xticks(xs)
        plt.xlabel("i")
        plt.ylabel(ylabel)
        plt.title(title)
        plt.grid(True, alpha=0.3)
        plt.tight_layout()
        plt.savefig(PLOTS / filename, dpi=140)
        plt.close()

    save_plot(stability, "худший критерий - лучший критерий", "Стабильность алгоритма", "stability.png")
    save_plot(quality, "лучший критерий", "Качество работы алгоритма", "quality.png")
    save_plot(cost, "максимальное время прогона, с", "Вычислительные затраты", "time.png")
    print(f"Сводка записана в {summary_path}")
    print(f"Графики записаны в {PLOTS}")


if __name__ == "__main__":
    main()
