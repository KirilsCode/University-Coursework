# Дано одновимірний масив, що складається з n цілих чисел.
# Обчислити суму модулів елементів масиву,
# розташованих після першого елемента, рівного нулю.
# Перетворити масив таким чином, щоб в першій його половині розташовувалися елементи,
# які стояли на парних позиціях,
# а в другій половині - елементи, що стояли на непарних позиціях.

import numpy as nm

n = 12

arr = nm.random.randint(-10, 10, n)
print("Початковий масив arr:", arr)

zero_positions = nm.where(arr == 0)[0]
if zero_positions.size == 0:
    sum_after = 0
else:
    first_zero_index = zero_positions[0]
    sum_after = nm.abs(arr[first_zero_index + 1:]).sum()

print("Сума модулів після першого нуля:", sum_after)


even_part = arr[::2]
odd_part  = arr[1::2]
new_arr = nm.concatenate((even_part, odd_part))

print("Перетворений масив B:", new_arr)