import math

s = 0
N = 50

for n in range(1, N+1):
    s = s + math.factorial(n) / math.factorial(2*n) * math.tan(1 / (5**n))

print('Сума', N, 'членів =', s)