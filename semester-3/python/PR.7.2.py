import numpy as np
import matplotlib.pyplot as plt

# Кускова функція f(x)
def f1(x): return np.sin(x)
def f2(x): return np.exp(-x**2)
def f3(x): return 1 / (1 + x**2)

a, b = -np.pi, np.pi
def f(x):
    return np.piecewise(x,
        [x < a, (x >= a) & (x <= b), x > b],
        [lambda t: f1(t) - f1(a),
         lambda t: f2(t) - f2(a),
         lambda t: f3(t) - f3(b) + f2(b) - f2(a)]
    )

def F(x, y):
    return 4*x*y + 4*x - 4*y - 2

# Побудова
x = np.linspace(-10, 10, 101)
y = f(x)
fig, axes = plt.subplots(1, 2, figsize=(7, 3))

axes[0].plot(x, y, 'k', lw=3)
axes[0].grid(True)
axes[0].set_title("f(x)")

t = np.linspace(-12, 12, 1200)
X, Y = np.meshgrid(t, t)
axes[1].contour(X, Y, F(X, Y), [0], colors='black', linewidths=6)
axes[1].set_xlim(-12, 12)
axes[1].set_ylim(-12, 12)
axes[1].set_aspect('equal')
axes[1].grid(False)
axes[1].set_title("F(x, y) = 0")

plt.tight_layout()
plt.show()
