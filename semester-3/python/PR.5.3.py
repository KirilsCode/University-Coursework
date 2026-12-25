import numpy as np
import matplotlib.pyplot as plt

N = 100
gray = 128
arm = 20

B = np.full((N, N), 255, dtype=np.uint8)

i, j = np.indices((N, N))
c = (N - 1) / 2

dist_y = np.abs(i - c)
dist_x = np.abs(j - c)

vertical = dist_x <= arm / 2
horizontal = dist_y <= arm / 2

plus_mask = vertical | horizontal

B[plus_mask] = gray

plt.imshow(B, cmap='gray', origin='lower', vmin=0, vmax=255, interpolation='nearest')
plt.axis('off')
plt.tight_layout(pad=0)
plt.savefig('Fig_5_3_plus.png', dpi=200, bbox_inches='tight', pad_inches=0)
plt.show()

