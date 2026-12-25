from random import randint


N = 12
a = [randint(1, 16) for i in range(N)]
b = [randint(1, 16) for i in range(N)]

print("a =", a)
print("b =", b)

#Спосіб 1 — через filter
result = list(filter(lambda elem: elem in b, a))

#Спосіб 2 — через генератор списку
#result = [elem for elem in a if elem in b]

print("Спільні елементи:", result)

T = tuple(zip(result[::2], result[1::2]))

print("Кортеж T =", T)