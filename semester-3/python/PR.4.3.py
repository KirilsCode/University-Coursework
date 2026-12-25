import Pokas as k

# Константи
print("CONST1 =", k.CONST1)
print("CONST2 =", k.CONST2)

# Функція 1 (з 1.3)
a = float(input("Введіть a: "))
b = float(input("Введіть b: "))
print("func1(a, b) =", k.func1(a, b))

# Функція 2 (з 4.2)
n = int(input("Введіть n: "))
x0 = int(input("Введіть x0: "))
x1 = int(input("Введіть x1: "))
print(f"x_{n} =", k.func2(n, x0, x1))