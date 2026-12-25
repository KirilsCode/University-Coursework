import math
from turtle import *

reset()

# масштабні множники
kx = 50
ky = 20

# малювання осей координат
color('red')
width(2)
# приблизне максимальне значення ординати функції
maxy = 20

up()
goto(-kx*10, 0)
down()
goto(kx*10, 0)

up()
goto(0, ky*maxy)
down()
goto(0, -ky*maxy)

# налаштування стилю кривої
color('blue')
width(3)

# початкове положення точки кривої
x = -6
y = x**2 + 6*x + 8 - 2*math.exp(x+2)
dx = 0.1

up()
goto(kx*x, ky*y)
down()


for i in range(200):
    y = x**2 + 6*x + 8 - 2*math.exp(x+2)
    goto(kx*x, ky*y)
    x = x + dx