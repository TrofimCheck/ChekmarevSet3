import csv
import matplotlib.pyplot as plt
from collections import defaultdict

filename = "results.csv"
data = []
with open(filename, newline="", encoding="utf-8") as f:
    reader = csv.DictReader(f)
    for row in reader:
        row["размер"] = int(row["размер"])
        row["лимит"] = int(row["лимит"])
        row["время_мкс"] = int(row["время_мкс"])
        data.append(row)

# Группировка по типу массива
by_type = defaultdict(list)
for row in data:
    by_type[row["тип"]].append(row)
for t in by_type:
    by_type[t].sort(key=lambda r: (r["алгоритм"], r["лимит"], r["размер"]))
array_types = ["случайный", "обратный", "почти"]
titles = {
    "случайный": "Время сортировки для случайных массивов",
    "обратный": "Время сортировки для массивов, отсортированных в обратном порядке",
    "почти": "Время сортировки для почти отсортированных массивов",
}
for arr_type in array_types:
    rows = by_type[arr_type]
    if not rows:
        continue
    curves = defaultdict(list)
    for r in rows:
        key = (r["алгоритм"], r["лимит"])
        curves[key].append((r["размер"], r["время_мкс"] / 1000.0))  # перевод в миллисекунды
    plt.figure(figsize=(10, 5))
    for (algo, limit), points in curves.items():
        points.sort()
        xs = [p[0] for p in points]
        ys = [p[1] for p in points]
        if algo == "merge":
            label = "Сортировка слиянием (merge)"
        else:
            label = f"Гибрид merge+insertion (порог = {limit})"
        plt.plot(xs, ys, label=label)

    plt.xlabel("Размер массива n")
    plt.ylabel("Время, мс")
    plt.ylim(0, 5)
    plt.title(titles.get(arr_type, arr_type))
    plt.legend()
    plt.grid(True, alpha=0.3)
    plt.tight_layout()
    plt.savefig(f"{arr_type}_время.png", dpi=300)
    plt.show()
