import numpy as np
import matplotlib.pyplot as plt

def f(x):
    return 3*np.cbrt((x-3)**2) - 2*x + 6


x = np.linspace(-4, 4, 9)
y = f(x)

print("  x\t\t y")
for xi, yi in zip(x, y):
    print(f"{xi:6.2f}\t{yi:10.6f}")


plt.plot(x, y, 'r', label='y(x)')
plt.plot(x, y, 'bo--', label='Ламана')
plt.axhline(color='black', lw=2)
plt.axvline(color='black', lw=2)
plt.xlabel('x')
plt.ylabel('y')
plt.legend()
plt.title('Графік функції y = 3∛((x−3)²) − 2x + 6')
plt.grid(True)
plt.show()
