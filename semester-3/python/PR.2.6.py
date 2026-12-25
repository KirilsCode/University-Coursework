from random import randint

N = int(input('N = '))
d = randint(0, 9)
print('Випадкова цифра =', d)

copie = N
count = 0
while copie:
    count += 1
    copie //= 10

pos = count // 2

x1 = (N // 10 ** (count - pos)) * 10 ** (count - pos + 1)
print(x1)
x1 += d * 10**(count - pos)
print(x1)
x2 = N % 10**(count - pos)
print(x2)
z = x1 + x2
print('z =', z)
