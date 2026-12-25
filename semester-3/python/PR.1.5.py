import cmath
import math

x = complex(input("copie = "))

y = (1 / math.tan(math.cos(2))) + (1/6) * (cmath.sin(6*x) ** 2) / cmath.cos(12*x)


yr = complex(round(y.real, 4), round(y.imag, 4))

print("round y =", yr)
print("copie + y =", x + y)
print("copie * y =", x * y)
print("copie / y =", x / y)