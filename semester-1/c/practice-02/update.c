#include <stdio.h>
#include <stdlib.h>

int main()
{
    int n;
    printf("Введіть к-сть елементів в послідовності: ");
    scanf("%d", &n);

    if (n <= 0) {
        printf("Послідовність не задана.\n");
        return 0;
    }

    int cur, prev, max, min;
    int neigh = 0;


    printf("Ввведіть елемент 1: ");
    scanf("%d", &cur);

    max = min = prev = cur;


    for (int i = 2; i <= n; i++) {
        printf("Ввведіть елемент %d: ", i);
        scanf("%d", &cur);

        if (cur > max) {
            max = cur;
        }
        if (cur < min) {
            min = cur;
        }

        if (cur == prev) {
            neigh = 1;
        }

        prev = cur;
    }


    if (max > 1) {
        printf("Найбільший елемент послідовності: %d \n" , max);
    } else {
        printf("Найбільший елемент послідовності не більше 1.\n");
    }


    printf("Найменший елемент: %d\n", min);


    if (neigh) {
        printf("В послідовності є хоча б два рівних сусідніх числа.\n");
    } else {
        printf("В послідовності немає рівних сусідніх чисел.\n");
    }

    return 0;
}

