from math import sin, exp

print('\tcopie','\t\t y','\t\t y**2','\texp(-y)')
print('\t--------------------------------------')

x = 1.0
while x <= 2.0:
    y = exp(-x**2) * sin(x)
    print('\t', round(x, 2), '\t', round(y, 3), '\t', round(y**2, 3), '\t', round(exp(-y), 3))
    x = x + 0.1