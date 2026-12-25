import numpy as np

A = np.array([[1, 2, 0],[3, 0, -1],[2, 1, -1]])
B = np.array([[ 2, 0, 1],[ 3, 0, 2],[-1, 1, 2]])

x = np.array([-6, -2, 3])

y = (B.dot(A) - A.dot(B)).dot(x)
print('y = (BA - AB).x =', y)

y2 = (A.dot(B) - B.dot(A)).dot(x)
print('(AB - BA).x =', y2)

u = np.linalg.inv(A).dot(x)
print('u = A^{-1}.x =', np.around(u, 4))

# максимальный элемент матрицы B
print('max(B) =', B.max())