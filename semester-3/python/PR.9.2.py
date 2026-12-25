import numpy as np
import matplotlib.pyplot as plt
from sympy import symbols, simplify, sqrt, diff, lambdify

plt.close('all')

# Символічні змінні
x = symbols('x')

# Твоя функція
f = (4 + 3*x**3) / (x**3 * sqrt((2 + x**3)**2))

# Перша і друга похідні
f1 = simplify(diff(f, x))
f2 = simplify(diff(f, x, 2))

print("f'(x) =", f1)
print("f''(x) =", f2)

# Перетворення в numpy-функції
F0 = lambdify(x, f, "numpy")
F1 = lambdify(x, f1, "numpy")
F2 = lambdify(x, f2, "numpy")

# --------- ВИБІР ДІАПАЗОНІВ (як у прикладі) ----------
# головне: не включати x = 0 та x = -1.2599 (розрив!)

X  = np.linspace(0.3, 2, 200)     # для f(x)
X1 = np.linspace(0.4, 1.8, 200)   # для f'(x)
X2 = np.linspace(0.6, 1.6, 200)   # для f''(x)

Y  = F0(X)
Y1 = F1(X1)
Y2 = F2(X2)

# ------------------- ГРАФІКИ -------------------
fig, ax = plt.subplots(1, 1, figsize=(8, 6))

ax.plot(X,  Y,  'b', linewidth=3, label='f(x)')
ax.plot(X1, Y1, 'r', linewidth=3, label="f'(x)")
ax.plot(X2, Y2, 'g', linewidth=3, label="f''(x)")

ax.legend(fontsize=12, loc='lower right')
ax.grid(True)

# --------- ТОЧКА ДТОЧНОЇ (можна будь-яку в нормальному діапазоні) ----------
x0 = 1
y0 = F0(x0)

ax.scatter(x0, y0, s=50, c='k')

# Дотична
k = F1(x0)
Xt = np.linspace(x0 - 0.5, x0 + 0.5, 200)
Yt = y0 + k * (Xt - x0)

ax.plot(Xt, Yt, '--k', linewidth=2, label="tangent")

# Нормаль
kn = -1 / k
Yn = y0 + kn * (Xt - x0)

ax.plot(Xt, Yn, '--m', linewidth=2, label="normal")


ax.legend()

plt.show()