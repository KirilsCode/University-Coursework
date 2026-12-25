#include <stdio.h>

int count_numb(int num) {
    int count = 0;
    while (num != 0) {
        num /= 10;
        count++;
    }
    return count;
}

int sum_numb(int num) {
    int sum = 0;
    while (num > 0) {
        sum += num % 10;
        num /= 10;
    }
    return sum;
}

int isIncreasing(int num) {
    int prev = num % 10;  // Отримуємо останню цифру
    num /= 10;

    while (num > 0) {
        int current = num % 10;  // Наступна цифра
        if (current >= prev) {
            return 0;  // Якщо поточна цифра не менша за попередню, послідовність не зростає
        }
        prev = current;  // Оновлюємо попередню цифру
        num /= 10;
    }
    return 1;  // Якщо всі цифри утворюють зростаючу послідовність
}

int isDecreasing(int num) {
    int prev = num % 10;  // Отримуємо останню цифру
    num /= 10;

    while (num > 0) {
        int current = num % 10;  // Наступна цифра
        if (current <= prev) {
            return 0;  // Якщо поточна цифра не більша за попередню, послідовність не спадає
        }
        prev = current;  // Оновлюємо попередню цифру
        num /= 10;
    }
    return 1;  // Якщо всі цифри утворюють строго спадну послідовність
}

int main() {
    int num;
    int count;
    int sum;

    printf("Введіть число: ");
    scanf("%d", &num);

    count = count_numb(num);
    printf("Кількість цифр: %d\n", count);

    sum = sum_numb(num);
    printf("Сума цифр: %d\n", sum);

    if (isIncreasing(num)) {
        printf("Цифри числа утворюють строго зростаючу послідовність.\n");
    } else {
        printf("Цифри числа не утворюють строго зростаючу послідовність.\n");
    }
    if (isDecreasing(num)) {
        printf("Цифри числа утворюють строго спадну послідовність.\n");
    } else {
        printf("Цифри числа не утворюють строго спадну послідовність.\n");
    }

    return 0;
}

