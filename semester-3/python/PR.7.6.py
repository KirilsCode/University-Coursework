import numpy as np
from matplotlib import pyplot as plt
plt.close('all')

N = 81
x = np.linspace(-4, 4, N)
X, Y = np.meshgrid(x, x)
Z = np.zeros((N, N))


SQ = np.sqrt(X**2 + Y**2)   # r = √(x² + y²)

C1 = (SQ <= 1)
C2 = (SQ > 1) & (SQ <= 2)
C3 = (SQ > 2) & (SQ <= 3)
C4 = (SQ > 3)

Z[C1] = 2 - SQ[C1]          # 2 − r       (r ≤ 1)
Z[C2] = 1                   # 1           (1 < r ≤ 2)
Z[C3] = 3 - SQ[C3]          # 3 − r       (2 < r ≤ 3)
Z[C4] = 0                   # 0           (r > 3)


fig = plt.figure(figsize=plt.figaspect(0.5))


ax1 = fig.add_subplot(1, 2, 1, projection='3d')
surf = ax1.plot_surface(X, Y, Z, rstride=1, cstride=1,
                        antialiased=False, cmap='hsv')
ax1.set_zlim(-0.01, 2.01)
ax1.set_xlabel('x'); ax1.set_ylabel('y'); ax1.set_zlabel('z')
ax1.set_title('Поверхня z = f(√(x²+y²)) (вузли [1,2,3])')
fig.colorbar(surf, shrink=0.5, aspect=10)


img = plt.imread('Fig_5_3_plus.png')
ax2 = fig.add_subplot(1, 2, 2)
ax2.imshow(img)

plt.show()


