from math import sin, exp

print('\tcopie','\t\t y','\t\t y**2','\texp(-y)')
print('\t--------------------------------------')


x_values = [1.0, 1.1, 1.2, 1.3, 1.4, 1.5, 1.6, 1.7, 1.8, 1.9, 2.0]

for x in x_values:
    y = exp(-x**2) * sin(x)
    print('\t', round(x, 2), '\t', round(y, 3), '\t', round(y**2, 3), '\t', round(exp(-y), 3))