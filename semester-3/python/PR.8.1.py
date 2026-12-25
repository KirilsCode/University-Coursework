import numpy as np
import matplotlib.pyplot as plt

plt.close('all')

A = np.array([0, 1, -2])
B = np.array([3, 1, 2])
C = np.array([4, -1, 1])

X, Y, Z = zip(A, B, C, A)

fig = plt.figure()
ax = fig.add_subplot(111, projection='3d')
ax.plot(X, Y, Z, linewidth=4, c='k')

ax.azim, ax.elev = 45, 20

AB = B - A
AC = C - A
BC = C - B

LAB, LAC, LBC = map(np.linalg.norm, [AB, AC, BC])
print('Довжини сторін:\tAB={:.4f}\tAC={:.4f}\tBC={:.4f}'.format(LAB, LAC, LBC))

def anglegrad(a, b):
    sp = np.dot(a, b)
    la = np.linalg.norm(a)
    lb = np.linalg.norm(b)
    alph = np.arccos(sp / (la * lb)) * 180 / np.pi
    return alph

aA = anglegrad(AB, AC)
aB = anglegrad(-AB, BC)
aC = anglegrad(-AC, -BC)
print('Кути трикутника:\tA={:.2f}\tB={:.2f}\tC={:.2f}'.format(aA, aB, aC))

S = np.linalg.norm(np.cross(AB, AC)) / 2
print('Площа трикутника:\tS = %6.5f' % S)

BA = A - B
x  = -np.dot(BA, AC) / np.dot(AC, AC)
E  = A + x * AC          
BE = E - B
h  = np.linalg.norm(BE)
print('Довжина висоти h = |BE|:\t{:.5f}'.format(h))

xBE, yBE, zBE = zip(B, E)
ax.plot(xBE, yBE, zBE, linewidth=4, c='g')

ax.scatter([E[0]], [E[1]], [E[2]], s=100, c='r')

ax.set_aspect('equal')
plt.show()