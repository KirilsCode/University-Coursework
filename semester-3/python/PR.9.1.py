import numpy as np
import matplotlib.pyplot as plt
from sympy import symbols, lambdify, solve, limit, oo
import warnings

plt.close('all')

x, y = symbols('x y')
f = (x**3 - 5*x) / (5 - 3*x**2)

# 2. Похила асимптота: y = a*x + b
a = limit(f/x, x, oo)
b = limit(f - a*x, x, oo)
fasm = a*x + b
print('Рівняння асимптоти: y =', fasm)

# 3. Корені знаменника (можливі вертикальні асимптоти)
sols = solve(5 - 3*x**2, x)
print('Корені знаменника:', sols)

# можна перевірити границі в цих точках
for r in sols:
    print('Границя в x =', r, '->', limit(f, x, r))

# 4. Переходимо до числових функцій для побудови графіка
F = lambdify(x, f, "numpy")
Fasm = lambdify(x, fasm, "numpy")

X = np.linspace(-4, 4, 2001)

warnings.filterwarnings('ignore')
Y = F(X)
Yasm = Fasm(X)

# 5. Графік функції
plt.plot(X, Y, 'b', linewidth=3, label='y(x)')

# 6. Графік похилої асимптоти
plt.plot(X, Yasm, '--r', linewidth=3, label='похила асимптота')

k = np.where(np.isinf(Y))[0]
for idx in k:
    plt.vlines(X[idx], -20, 20, linestyle='--', color='g')

# 8. Осьові лінії та сітка
plt.axhline(color='k')   # вісь Ox
plt.axvline(color='k')   # вісь Oy
plt.grid(True)
plt.xlim(-4, 4)
plt.ylim(-20, 20)
plt.legend()
plt.title('y = (x^3 - 5x) / (5 - 3x**2)')

plt.show()