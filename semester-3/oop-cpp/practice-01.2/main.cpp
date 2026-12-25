/*Створити динамічну матрицю розміру N×M, заповнює її числами, введеними користувачем,
 *виводить початкову матрицю, потім видаляє вибраний користувачем рядок x та стовпець y,
 *формує нову матрицю розміру (N-1)×(M-1),
 *виводить її на екран і наприкінці звільняє всю виділену пам’ять.*/

#include <iostream>
using namespace std;

void inputArray(int **array, int N, int M) {
    cout << "Введіть елементи масиву " << N << "x" << M << ":\n";
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            cout << "Елемент [" << i << "][" << j << "]: ";
            cin >> array[i][j];
        }
    }
}

void printArray(int **array, int N, int M) {
    cout << "Масив:\n";
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            cout << array[i][j] << " ";
        }
        cout << "\n";
    }
}

void delj(int **matrix, int N, int M, int x, int y, int **newMatrix) {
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

    cout << "Введіть розмір матриці (NхM):\n";
    cin >> N >> M;

    cout << "Введіть номер строчки для видалення: ";
    cin >> x;

    cout << "Введіть номер стовбця для видалення: ";
    cin >> y;


    int **array = new int*[N];
    for (int i = 0; i < N; i++) {
        array[i] = new int[M];
    }

    inputArray(array, N, M);
    printArray(array, N, M);


    int **newMatrix = new int*[N-1];
    for (int i = 0; i < N-1; i++) {
        newMatrix[i] = new int[M-1];
    }


    delj(array, N, M, x, y, newMatrix);


    cout << "Нова матриця , після видалення строчки " << x << " і стовбця " << y << ":\n";
    for (int i = 0; i < N-1; i++) {
        for (int j = 0; j < M-1; j++) {
            cout << newMatrix[i][j] << " ";
        }
        cout << "\n";
    }


    for (int i = 0; i < N; i++) {
        delete[] array[i];
    }
    delete[] array;

    for (int i = 0; i < N-1; i++) {
        delete[] newMatrix[i];
    }
    delete[] newMatrix;

    return 0;
}