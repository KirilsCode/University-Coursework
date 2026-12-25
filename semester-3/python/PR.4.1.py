from random import randint

a = [randint(1, 16) for i in range(12)]
b = [randint(1, 16) for i in range(12)]

result = [elem for elem in a if elem in b]

T = tuple(zip(result[::2], result[1::2]))

print("Перший список a:", a)
print("Другий список b:", b)
print("Спільні елементи:", result)
print("Кортеж:", T)

fw = 'PR.4.1.txt'

with open(fw, 'w') as f:
    f.write(str(a) + '\n')
    f.write(str(b) + '\n')
    f.write(str(result) + '\n')
    f.write(str(T) + '\n')

print("\nДані збережено у файл:", fw)


with open(fw, 'r') as f:
    lines = f.readlines()

print("\nВміст файлу:")
for line in lines:
    print(line.strip())

