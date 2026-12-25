/*Є масив, який задає користувач.
Треба знайти індекс мін та макс елементу та
порахувати добуток між ними. */


#include <iostream>
using namespace std;

void enter_arr(int* arr, int size_of_arr) {
    cout << "Enter array: " << endl;
    for (int i = 0; i < size_of_arr; i++) {
        cout << "Element " << i + 1 << ": ";
        cin >> arr[i];
    }
}

int search_min(int* arr, int size_of_arr) {
    int position_min = 0;
    for (int i = 1; i < size_of_arr; i++) {
        if (arr[i] < arr[position_min]) {
            position_min = i;
        }
    }
    return position_min;
}

int search_max(int* arr, int size_of_arr) {
    int position_max = 0;
    for (int i = 1; i < size_of_arr; i++) {
        if (arr[i] > arr[position_max]) {
            position_max = i;
        }
    }
    return position_max;
}

int multilpy(int* arr,  int position_min , int position_max ) {
    int umnozheniye = 1;
    for (int i = position_min; i <= position_max; i++) {
        umnozheniye *= arr[i];
    }
    return umnozheniye;
}

int main() {
    int size_of_arr;
    cout << "Enter size of arr: ";
    cin >> size_of_arr;

    int* arr = new int[size_of_arr];

    enter_arr(arr, size_of_arr);
    int position_min = search_min(arr, size_of_arr);
    int position_max = search_max(arr, size_of_arr);

    if (position_min > position_max) {
        int change = position_min;
        position_min = position_max;
        position_max = change;
    }

    int umnozheniye = multilpy(arr, position_min, position_max);

    cout << "Result: " << umnozheniye << endl;
    delete[] arr;
    return 0;
}