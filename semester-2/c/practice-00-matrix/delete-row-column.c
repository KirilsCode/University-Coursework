#include <stdio.h>
#include <stdlib.h>

void inputArray(int **array, int N, int M) {
    printf("Введіть елементи масиву %dx%d:\n", N, M);
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            printf("Елемент [%d][%d]: ", i, j);
            scanf("%d", &array[i][j]);
        }
    }
}
 

void printArray(int **array, int N, int M) {
    printf("Масив:\n");
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            printf("%d ", array[i][j]);
        }
        printf("\n");
    }
}

void delj(int **matrix, int N, int M, int x, int y, int newMatrix[][M-1]) {
    int newRow = 0;
    for (int i = 0; i < N; i++) {
        if (i == x)  
            continue;
        int newCol = 0;
        for (int j = 0; j < M; j++) {
            if (j == y) 
                continue;
            newMatrix[newRow][newCol] = matrix[i][j];
            newCol++;
        }
        newRow++;
    }
}
    
int main() {
    int N, M;
    int x, y;
    
    printf("Введіть розмір матриці (NхM):\n");
    scanf("%d %d", &N, &M);
    
    printf("Введіть номер строчки для видалення: ");
    scanf("%d", &x);
    
    printf("Введіть номер стовбця для видалення: ");
    scanf("%d", &y);
    if (N < 2 || M < 2 || x < 0 || x >= N || y < 0 || y >= M) return 1;
    
    
    int **array = (int **)malloc(N * sizeof(int *));
    for (int i = 0; i < N; i++) {
        array[i] = (int *)malloc(M * sizeof(int));
    }
   
    inputArray(array, N, M);
    printArray(array, N, M);
    
   
    int newMatrix[N-1][M-1];
    
   
    delj(array, N, M, x, y, newMatrix);
   
   
    printf("Нова матриця , після видалення строчки %d і стовбця %d:\n", x, y);
    for (int i = 0; i < N-1; i++) {
        for (int j = 0; j < M-1; j++) {
            printf("%d ", newMatrix[i][j]);
        }
        printf("\n");
    }
    
   
    for (int i = 0; i < N; i++) {
        free(array[i]);
    }
    free(array);
   
    return 0;
}