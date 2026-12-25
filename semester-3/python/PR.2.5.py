from random import randint

N = 15
A, B = -20, 20

L = [randint(A, B) for i in range(N)]
print(L)

pos = 0
neg = 0

for x in L:
    if x > 0:
        pos += 1
    elif x < 0:
        neg += 1

if pos > neg:
    print('Більше додатних чисел:', pos)
elif neg > pos:
    print('Більше від’ємних чисел:', neg)
else:
    print('Кількість додатних і від’ємних однакова:', pos)