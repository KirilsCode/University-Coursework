import numpy as np
import matplotlib.pyplot as plt
from sympy import symbols, simplify, diff, lambdify, solve

plt.close('all')

# ---------- 1. Создаем переменные ----------
x, y = symbols('x y')

# ---------- 2. Твоя кривая: эллипс ----------
F = 8*x**2 + 4*x*y + 5*y**2 + 16*x + 4*y - 28

# ---------- 3. Частные производные ----------
Fx = simplify(diff(F, x))
Fy = simplify(diff(F, y))

# ---------- 4. Преобразование F для построения ----------
Fim = lambdify((x, y), F, 'numpy')

# ---------- 5. Интервалы (подбираются вручную) ----------
xl = np.linspace(-5, 5, 301)
yl = np.linspace(-5, 5, 301)
X, Y = np.meshgrid(xl, yl)
Z = Fim(X, Y)

# ---------- 6. Рисуем эллипс ----------
fig, ax = plt.subplots(1, 1, figsize=(8, 6))

ax.contourf(X, Y, Z, [Fim(0,0), 0], colors='c', extend='min')
ax.contour(X, Y, Z, [0], colors='k', linewidths=4)
ax.axis('equal')

# ---------- 7. Выбор пяти абсцисс ----------
x_points = [-3, -1, 0, 1.5, 3]   # любые 5 значений, можешь менять

# ---------- 8. Для каждой точки — ищем y, строим касательную и нормаль ----------
colors_tangent = ['r', 'r', 'r', 'r', 'r']
colors_normal  = ['b', 'b', 'b', 'b', 'b']

for i, x0 in enumerate(x_points):

    # --- ищем y0, решив F(x0, y)=0 ---
    yr = solve(F.subs(x, x0), y)

    # выбираем первый корень
    y0 = float(yr[0])

    # рисуем точку
    ax.scatter(x0, y0, s=80, c='r')

    # --- подставляем в Fx, Fy ---
    Fx0 = float(Fx.subs([(x, x0), (y, y0)]))
    Fy0 = float(Fy.subs([(x, x0), (y, y0)]))

    # --- формулы касательной и нормали ---
    eqt = Fx0*(x - x0) + Fy0*(y - y0)       # касательная
    eqn = Fx0*(y - y0) - Fy0*(x - x0)       # нормаль

    # --- перевод в numpy ---
    EqT = lambdify((x, y), eqt, 'numpy')
    EqN = lambdify((x, y), eqn, 'numpy')

    Zt = EqT(X, Y)
    Zn = EqN(X, Y)

    # --- рисуем касательную ---
    ax.contour(X, Y, Zt, [0], colors=colors_tangent[i],
               linewidths=2, linestyles='dashed')

    # --- рисуем нормаль ---
    ax.contour(X, Y, Zn, [0], colors=colors_normal[i],
               linewidths=2, linestyles='dashdot')

plt.title("Еліпс та 5 дотичних і нормалей (варіант №9)")
plt.show()