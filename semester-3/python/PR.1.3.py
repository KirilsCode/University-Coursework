import math

a = float(input("a = "))
b = float(input("b = "))

z = ((1 - (a/b) ** (-2)) * a**2) / ((math.sqrt(a) - math.sqrt(b))**2 + 2 * math.sqrt(a*b))

print("z =", z)