import numpy as np
import matplotlib.pyplot as plt
from matplotlib.animation import FuncAnimation


xmin, xmax = 0, np.pi
tmax = 2 * np.pi
nframes = 100


fig = plt.figure()
ax = plt.axes(xlim=(xmin, xmax), ylim=(-1, 1))
line, = ax.plot([], [], lw=3, color='r')
ttl = ax.text(1.5, 0.8, '', fontsize=12)



def u(x, t):
    return 0.5*((np.sin(x - t))**2 + (np.cos(x + t))**2 - 1)


def init():
    line.set_data([], [])
    ttl.set_text('')
    return line, ttl


def animate(i):
    x = np.linspace(xmin, xmax, 100)
    t = i * tmax / nframes
    y = u(x, t)
    ttl.set_text(f't = {t:.2f}')
    line.set_data(x, y)
    return line, ttl


anim = FuncAnimation(fig, animate, init_func=init, frames=nframes, interval=80, blit=True)

plt.show()
