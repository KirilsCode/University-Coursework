import numpy as np
import matplotlib.pyplot as plt
from matplotlib.animation import FuncAnimation

nframes = 100
tmin, tmax = 0, np.pi/3

def X(t): return 3*(np.cos(t) + t*np.sin(t))
def Y(t): return 3*(np.sin(t) - t*np.cos(t))

x = X(np.linspace(tmin, tmax, 400))
y = Y(np.linspace(tmin, tmax, 400))

fig = plt.figure()
ax = plt.axes(xlim=(2.8, 4.5), ylim=(-0.2, 1.2))
ax.plot(x, y, 'k', lw=2)
pt, = ax.plot([X(tmin)], [Y(tmin)], 'ro', markersize=10)
ttl = ax.text(0, 9, '', ha='center')

def animate(i):
    tp = tmin + i * (tmax - tmin) / nframes
    xp, yp = X(tp), Y(tp)
    pt.set_data([xp], [yp])
    ttl.set_text(f't = {tp:.2f}')
    return pt, ttl

anim = FuncAnimation(fig, animate, frames=nframes, interval=50, blit=False)
plt.show()


