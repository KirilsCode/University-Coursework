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
    int *end = arr + N;
    for (int *p = arr; p < end; p++) {
        scanf("%d", p);
    }
}

void Min_Max(int *arr) {
    int *end = arr + N;
    for (int *i_ptr = arr; i_ptr < end; i_ptr++) {
        int *minind_ptr = i_ptr;
        int min = *i_ptr;

        for (int *x_ptr = i_ptr; x_ptr < end; x_ptr++) {
            if (min >= *x_ptr) {
                min = *x_ptr;
                minind_ptr = x_ptr;
            }
        }

        int c = *i_ptr;
        *i_ptr = *minind_ptr;
        *minind_ptr = c;
    }
}

int minXmax(int *arr) {
    int C = 1;
    int *end = arr + (N - 1);
    for (int *p = arr + 1; p < end; p++) {
        C *= *p;
    }
    return C;
}

void Output(int *arr, int S) {
    int *end = arr + N;
    for (int *p = arr; p < end; p++) {
        printf("%d ", *p);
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

