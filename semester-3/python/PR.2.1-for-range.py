from math import sin, exp

print('\tcopie','\t\t y','\t\t y**2','\texp(-y)')
print('\t--------------------------------------')

for i in range(11):
    x = 1 + i * 0.1
    y = exp(-x**2) * sin(x)
    print('\t', round(x, 2), '\t', round(y, 3), '\t', round(y**2, 3), '\t', round(exp(-y), 3))