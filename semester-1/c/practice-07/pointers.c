#include <stdio.h>

#define MAX_SIZE 100
int N;

void Input_N() {
    printf("Введите N = ");
    scanf("%d", &N);
    if (N > MAX_SIZE) {
        printf("Ошибка: N должно быть меньше или равно %d.\n", MAX_SIZE);
        return;
    }
}

void Input(int *arr) {
    puts("Enter arr: ");
    for (int i = 0; i < N; i++) {
        scanf("%d", (arr + i));
    }
}

void Min_Max(int *arr) {
    for (int i = 0; i < N; i++) {
        int min = *(arr + i);
        int minind = i;
        for (int x = i; x < N; x++) {
            if (min >= *(arr + x)) {
                min = *(arr + x);
                minind = x;
            }
        }

        int c = *(arr + i);
        *(arr + i) = *(arr + minind);
        *(arr + minind) = c;
    }
}

int minXmax(int *arr) {
    int C = 1;
    for (int i = 1; i < N - 1; i++) {
        C *= *(arr + i);
    }
    return C;
}

void Output(int *arr, int S) {
    for (int i = 0; i < N; i++) {
        printf("%d ", *(arr + i));
    }
    printf("\n");
    printf("Proizv: %d \n", S);
}

int main() {
    Input_N();

    if (N > MAX_SIZE || N <= 0) {
        return 1;
    }

    int arr[MAX_SIZE];
    Input(arr);
    Min_Max(arr);
    int S = minXmax(arr);
    Output(arr, S);

    return 0;
}
