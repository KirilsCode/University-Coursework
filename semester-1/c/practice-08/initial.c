#include <stdio.h>

void inputArray(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        scanf("%d", &arr[i]);
    }
}

void replaceElements(int arr[], int arr1[], int n, int k) {
    for (int i = 0; i < n; i++) {
        if (arr1[i] % k == 0) {
            arr1[i] = arr[i];
        }
    }
}

void printArray(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    int n, k;

    printf("Vvedite kolvo elementov v massivah: ");
    scanf("%d", &n);

    printf("Vvedite znachenie k: ");
    scanf("%d", &k);

    int arr[n];
    int arr1[n];

    printf("Vvedite elementi arr: ");
    inputArray(arr, n);

    printf("Vvedite elementi arr1: ");
    inputArray(arr1, n);

    replaceElements(arr, arr1, n, k);

    printf("Noviy massiv:\n");
    printArray(arr1, n);

    return 0;
}
