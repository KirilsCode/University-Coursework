import math

def elem(n):
    return n / (math.factorial(2*n - 1) * (2*n + 1)**2)

alph = 0.001
n = 1
sgn = -1
a = sgn * elem(n)
S = 0.0

while abs(a) > alph:
    S += a
    n += 1
    sgn = -sgn
    a = sgn * elem(n)

print('Сума ряду=', round(S, 4), ', n=', n, sep='')

