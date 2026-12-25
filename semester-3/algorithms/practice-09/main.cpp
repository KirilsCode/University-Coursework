#include <algorithm>
#include <iostream>
#include <random>
#include <chrono>

using namespace std;

int* create_best_case_array(int n) {
    int* arr = new int[n];
    for (int i = 0; i < n; i++) {
        arr[i] = i;
    }
    return arr;
}

int* create_worst_case_array(int n) {
    int* arr = new int[n];
    for (int i = 0; i < n; i++) {
        arr[i] = n - 1 - i;
    }
    return arr;
}

int* create_average_case_array(int n) {
    int* arr = new int[n];
    srand(time(NULL));
    for (int i = 0; i < n; i++) {
        arr[i] = rand() % n;
    }
    return arr;
}

pair<long long, long long> Insertionsort(int arr[], int n, double& time_ms) {
    auto start = chrono::high_resolution_clock::now();

    long long C = 0; // C - порівняння
    long long M = 0; // M - переміщення

    int* a = new int[n];
    for (int i = 0; i < n; i++) {
        a[i] = arr[i];
    }

    for (int j = 1; j < n; j++) {
        int key = a[j];
        M++;
        int i = j - 1;

        while (i >= 0) {
            C++;
            if (a[i] > key) {
                a[i + 1] = a[i];
                M++;
                i = i - 1;
            }
            else {
                break;
            }
        }
        a[i + 1] = key;
        M++;
    }

    delete[] a;

    auto end = chrono::high_resolution_clock::now();
    chrono::duration<double, milli> duration = end - start;
    time_ms = duration.count();

    return { C, M };
}

pair<long long, long long> Bubblesort(int arr[], int n, double& time_ms) {
    auto start = chrono::high_resolution_clock::now();

    long long C = 0;
    long long M = 0;

    int* a = new int[n];
    for (int i = 0; i < n; i++) {
        a[i] = arr[i];
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            C++;
            if (a[j] > a[j + 1]) {
                swap(a[j], a[j + 1]);
                M += 3;
            }
        }
    }

    delete[] a;

    auto end = chrono::high_resolution_clock::now();
    chrono::duration<double, milli> duration = end - start;
    time_ms = duration.count();

    return { C, M };
}

pair<long long, long long> Insertion_Shell(int arr[], int n, double& time_ms) {
    auto start = chrono::high_resolution_clock::now();

    long long C = 0;
    long long M = 0;

    int* a = new int[n];
    for (int i = 0; i < n; i++) {
        a[i] = arr[i];
    }

    int gap = n / 2;

    while (gap > 0) {
        for (int i = gap; i < n; i++) {
            int key = a[i];
            M++;
            int j = i - gap;

            while (j >= 0) {
                C++;
                if (a[j] > key) {
                    a[j + gap] = a[j];
                    M++;
                    j = j - gap;
                }
                else {
                    break;
                }
            }
            a[j + gap] = key;
            M++;
        }
        gap = gap / 2;
    }

    delete[] a;

    auto end = chrono::high_resolution_clock::now();
    chrono::duration<double, milli> duration = end - start;
    time_ms = duration.count();

    return { C, M };
}

void run_tests(int n) {
    int* best_array = create_best_case_array(n);
    int* worst_array = create_worst_case_array(n);
    int* avg_array = create_average_case_array(n);

    cout << "\n========================================" << endl;
    cout << "Тест для n = " << n << endl;
    cout << "========================================" << endl;
    cout << "Алгоритм          | Best (C/M/Time)           | Worst (C/M/Time)          | Average (C/M/Time)" << endl;
    cout << "---------------------------------------------------------------------------------------------------" << endl;

    double time_best, time_worst, time_avg;


    pair<long long, long long> best_insert = Insertionsort(best_array, n, time_best);
    pair<long long, long long> worst_insert = Insertionsort(worst_array, n, time_worst);
    pair<long long, long long> avg_insert = Insertionsort(avg_array, n, time_avg);
    cout << "Insertion Sort     | "
        << best_insert.first << "/" << best_insert.second << "/" << time_best << "ms | "
        << worst_insert.first << "/" << worst_insert.second << "/" << time_worst << "ms | "
        << avg_insert.first << "/" << avg_insert.second << "/" << time_avg << "ms" << endl;


    pair<long long, long long> best_bubble = Bubblesort(best_array, n, time_best);
    pair<long long, long long> worst_bubble = Bubblesort(worst_array, n, time_worst);
    pair<long long, long long> avg_bubble = Bubblesort(avg_array, n, time_avg);
    cout << "Bubble Sort        | "
        << best_bubble.first << "/" << best_bubble.second << "/" << time_best << "ms | "
        << worst_bubble.first << "/" << worst_bubble.second << "/" << time_worst << "ms | "
        << avg_bubble.first << "/" << avg_bubble.second << "/" << time_avg << "ms" << endl;


    pair<long long, long long> best_shell = Insertion_Shell(best_array, n, time_best);
    pair<long long, long long> worst_shell = Insertion_Shell(worst_array, n, time_worst);
    pair<long long, long long> avg_shell = Insertion_Shell(avg_array, n, time_avg);
    cout << "Shell Sort         | "
        << best_shell.first << "/" << best_shell.second << "/" << time_best << "ms | "
        << worst_shell.first << "/" << worst_shell.second << "/" << time_worst << "ms | "
        << avg_shell.first << "/" << avg_shell.second << "/" << time_avg << "ms" << endl;

    delete[] best_array;
    delete[] worst_array;
    delete[] avg_array;
}

int main() {
    cout << "==================================================================" << endl;
    cout << "  Результат сортувань: Insertion, Bubble, Shell" << endl;
    cout << "  C - порівняння, M - переміщення, Time - час в мс" << endl;
    cout << "==================================================================" << endl;

    run_tests(100);
    run_tests(1000);
    run_tests(10000);
    run_tests(100000);

    return 0;
}