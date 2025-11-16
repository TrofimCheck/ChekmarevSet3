# Чекмарев Трофим Владимирович
# Группа: БПИ-245
# Задание: Set3 A1

import math
import numpy as np
import matplotlib.pyplot as plt

# Круги
x1, y1, r1 = 1.0, 1.0, 1.0
x2, y2, r2 = 1.5, 2.0, math.sqrt(5) / 2.0
x3, y3, r3 = 2.0, 1.5, math.sqrt(5) / 2.0

# Точная площадь
S_true = 0.25 * math.pi + 1.25 * math.asin(0.8) - 1


# Возвращает (left, right, bottom, top) для узкого или широкого прямоугольника
def bounding_box(box_type="narrow"):
    if box_type == "narrow":
        left = max(x1 - r1, x2 - r2, x3 - r3)
        right = min(x1 + r1, x2 + r2, x3 + r3)
        bottom = max(y1 - r1, y2 - r2, y3 - r3)
        top = min(y1 + r1, y2 + r2, y3 + r3)
    else:  # "wide"
        left = min(x1 - r1, x2 - r2, x3 - r3)
        right = max(x1 + r1, x2 + r2, x3 + r3)
        bottom = min(y1 - r1, y2 - r2, y3 - r3)
        top = max(y1 + r1, y2 + r2, y3 + r3)
    return left, right, bottom, top


# Оценка площади пересечения трёх кругов методом Монте-Карло
def estimate_area_mc(N, box_type="narrow", rng=None):
    if rng is None:
        rng = np.random.default_rng(0)
    left, right, bottom, top = bounding_box(box_type)
    width = right - left
    height = top - bottom
    rect_area = width * height
    xs = left + width * rng.random(N)
    ys = bottom + height * rng.random(N)
    inside = ((xs - x1) ** 2 + (ys - y1) ** 2 <= r1 * r1) & ((xs - x2) ** 2 + (ys - y2) ** 2 <= r2 * r2) & (
        (xs - x3) ** 2 + (ys - y3) ** 2 <= r3 * r3)
    return rect_area * inside.mean()


# Экспериментальные замеры
Ns = list(range(100, 100001, 500))
areas_narrow = []
areas_wide = []
relerr_narrow = []
relerr_wide = []
rng_narrow = np.random.default_rng(12345)
rng_wide = np.random.default_rng(54321)
for N in Ns:
    a_n = estimate_area_mc(N, box_type="narrow", rng=rng_narrow)
    a_w = estimate_area_mc(N, box_type="wide", rng=rng_wide)
    areas_narrow.append(a_n)
    areas_wide.append(a_w)
    relerr_narrow.append(abs(a_n - S_true) / S_true)
    relerr_wide.append(abs(a_w - S_true) / S_true)

# График 1
plt.figure(figsize=(10, 5))
plt.plot(Ns, areas_narrow, label="Узкий прямоугольник")
plt.plot(Ns, areas_wide, label="Широкий прямоугольник")
plt.axhline(S_true, linestyle="--", color="gray", label="Точное значение $S$")
plt.xlabel("N (число случайных точек)")
plt.ylabel("Оценка площади")
plt.title("Зависимость оценки площади от N и масштаба прямоугольника")
plt.legend()
plt.grid(True, alpha=0.3)
plt.tight_layout()
plt.savefig("plots/graph1.png", dpi=300, bbox_inches="tight")
plt.show()

# График 2
plt.figure(figsize=(10, 5))
plt.plot(Ns, relerr_narrow, label="Узкий прямоугольник")
plt.plot(Ns, relerr_wide, label="Широкий прямоугольник")
plt.xlabel("N (число случайных точек)")
plt.ylabel("Относительная ошибка")
plt.title("Зависимость относительной ошибки от N и масштаба прямоугольника")
plt.yscale("log")
plt.grid(True, which="both", alpha=0.3)
plt.legend()
plt.tight_layout()
plt.savefig("plots/graph2.png", dpi=300, bbox_inches="tight")
plt.show()
