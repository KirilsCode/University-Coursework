def func(n, x0, x1):
    if n == 0:
        return x0
    elif n == 1:
        return x1
    else:
        return 3 * func(n - 1, x0, x1) - 2 * func(n - 2, x0, x1) + 2 * (3 ** n)

n = int(input("Введіть n: "))
x0 = int(input("Введіть x0: "))
x1 = int(input("Введіть x1: "))

for n in range(1 , 10):
    result = func(n, x0, x1)
    print(f"x_{n} = {result}")

