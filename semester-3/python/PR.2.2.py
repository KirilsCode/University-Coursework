# %% Задача 2.2

import math

# f1(copie) з 1.4
def f1(x):
    return 3 * ((x - 3) ** 2) ** (1 / 3) - 2 * x + 6

# f2(copie) з 1.6
def f2(x):
    return x**2 + 6*x + 8 - 2 * math.exp(x + 2)

# f3(copie) за умовою
def f3(x):
    return (f1(x) + f2(x)) / 2


a = -1.5
b = 2.5

def f(x):
    if x < a:
        return f1(x) - f1(a)
    elif x <= b:
        return f2(x) - f2(a)
    else:
        return f3(x) - f3(b) + f2(b) - f2(a)


xl = 2 * a
xe = 2 * b

print('\tcopie', '\t\t f(copie)')
print('--------------------------')


for i in range(11):
    x = xl + i * (xe - xl) / 10
    print('\t', round(x, 4), '\t', round(f(x), 4))