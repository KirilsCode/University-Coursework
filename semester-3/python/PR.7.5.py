import numpy as np
import matplotlib.pyplot as plt
import matplotlib.gridspec as gridspec

plt.close('all')

def f(x):
    return np.piecewise(x,[x <= 1, x > 1],[lambda x: 1 - x**2, 0]
    )
def F1(x, y):
    return f(np.sqrt(x**2 + y**2))

def F2(x, y):
    return f(np.abs(x))


x = np.linspace(-4, 4, 161)
z = f(np.abs(x))
X, Y = np.meshgrid(x, x)
Z1 = F1(X, Y)
Z2 = F2(X, Y)


fig = plt.figure(figsize=(10, 7))
gs = gridspec.GridSpec(2, 2, height_ratios=[1, 2], hspace=0.35, wspace=0.25)


ax1 = fig.add_subplot(gs[0, 0])
ax1.plot(x, z, lw=3, c='k')
ax1.set_title("f(|x|)")
ax1.grid(True)


ax2 = fig.add_subplot(gs[0, 1], projection='3d')
ax2.plot_wireframe(X, Y, Z2, rstride=8, cstride=2, color='b')
ax2.set_title("F₂(x,y)=f(|x|)")


ax3 = fig.add_subplot(gs[1, :], projection='3d')
ax3.plot_surface(X, Y, Z1, rstride=1, cstride=1)
ax3.set_title("F₁(x,y)=f(√(x²+y²))")

plt.show()



