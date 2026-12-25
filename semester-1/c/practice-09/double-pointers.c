#include <stdio.h>
#include <stdlib.h>

#define N 3

void inputArray(int **array) {
    printf("Введите элементы массива %dx%d:\n", N, N);
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("Элемент [%d][%d]: ", i, j);
            scanf("%d", (*(array + i) + j));
        }
    }
}

void printArray(int **array) {
    printf("Массив:\n");
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%d ", *(*(array + i) + j));
        }
        printf("\n");
    }
}

int calculateDiagonalProduct(int **array) {
    int diagonal = 1;
    for (int i = 0; i < N; i++) {
        diagonal *= *(*(array + i) + (N - i - 1));
    }
    return diagonal;
}

int main() {

    int **numbers = (int **)malloc(N * sizeof(int *));
    for (int i = 0; i < N; i++) {
        numbers[i] = (int *)malloc(N * sizeof(int));
    }

    inputArray(numbers);
    printArray(numbers);

    int diagonalProduct = calculateDiagonalProduct(numbers);
    printf("Произведение элементов побочной диагонали: %d\n", diagonalProduct);


    for (int i = 0; i < N; i++) {
        free(numbers[i]);
    }
    free(numbers);

    return 0;
}

