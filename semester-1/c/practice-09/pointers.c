#include <stdio.h>

#define N 3

void inputArray(int array[N][N]) {
    printf("Введите элементы массива %dx%d:\n", N, N);
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("Элемент [%d][%d]: ", i, j);
            scanf("%d", (*(array + i) + j));  // Используем указатели для доступа к элементам массива
        }
    }
}

void printArray(int array[N][N]) {
    printf("Массив:\n");
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%d ", *(*(array + i) + j));  // Используем указатели для доступа к элементам массива
        }
        printf("\n");
    }
}

int calculateDiagonalProduct(int array[N][N]) {
    int diagonal = 1;
    for (int i = 0; i < N; i++) {
        diagonal *= *(*(array + i) + (N - i - 1));  // Используем указатели для доступа к элементам массива
    }
    return diagonal;
}

int main() {
    int numbers[N][N];

    inputArray(numbers);

    printArray(numbers);

    int diagonalProduct = calculateDiagonalProduct(numbers);
    printf("Произведение элементов побочной диагонали: %d\n", diagonalProduct);

    return 0;
}

