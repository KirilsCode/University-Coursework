import numpy as np


A = np.array([[2, -1, 3],[3,  1, -5],[4, -1, 1]])
b = np.array([3, 0, 3])

x = np.linalg.solve(A, b)
print("Розв'язок за допомогою solve =", x)


Ainv = np.linalg.inv(A)
x = Ainv.dot(b)
print("Розв'язок за допомогою оберненої матриці =", x)


d = np.linalg.det(A)
B = b[:, None]

A1 = np.hstack((B, A[:,1:]))
A2 = np.hstack((A[:,0:1], B, A[:,2:3]))
A3 = np.hstack((A[:,0:2], B))

d1 = np.linalg.det(A1)
d2 = np.linalg.det(A2)
d3 = np.linalg.det(A3)

print("Допоміжні матриці:")
print('A1=\n', A1, '\nA2=\n', A2, '\nA3=\n', A3)

x = np.array([d1, d2, d3]) / d
print("Розв'язок методом Крамера =", x)