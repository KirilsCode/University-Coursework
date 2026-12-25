// #include <iostream>
// #include <stack>
// using namespace std;
//
// int main() {
//     int temperatures[] = {30,38,30,36,35,40,28};
//     int size = 7;
//     int result[7] = {0};
//
//     stack<int> st;
//
//     for (int i = 0; i < size; i++) {
//         //Поки стек не порожній і поточна температура вища за температуру дня на вершині стеку
//         while (!st.empty()) {
//             int prevIndex = st.top();
//             int prevTemp = temperatures[prevIndex];
//             int currentTemp = temperatures[i];
//
//             if (currentTemp > prevTemp) {
//                 st.pop();
//                 result[prevIndex] = i - prevIndex;
//             }
//             else {
//                 break;
//             }
//         }
//
//
//         st.push(i); // Додаємо поточний день у стек (поки що не знайшли теплішого)
//
//     }
//
//
//     cout << "Результат: ";
//     for (int i = 0; i < size; i++) {
//         cout << result[i] << " ";
//     }
//     cout << endl;
//
//     return 0;
// }

#include <iostream>
using namespace std;


void calculateWarmerDays(int temperatures[], int size, int result[]) {
    const int MAX_SIZE = 1000;
    int st[MAX_SIZE];
    int top = -1;

    for (int i = 0; i < size; i++) {
        while (top != -1) {
            int prevIndex = st[top];
            int prevTemp = temperatures[prevIndex];
            int currentTemp = temperatures[i];

            if (currentTemp > prevTemp) {
                top--;
                result[prevIndex] = i - prevIndex;
            } else {
                break;
            }
        }

        top++;
        st[top] = i;
    }
}

int main() {
    int temperatures[] = {30, 38, 30, 36, 35, 40, 28};
    int size = 7;
    int result[7] = {0};


    calculateWarmerDays(temperatures, size, result);

    cout << "Результат: ";
    for (int i = 0; i < size; i++) {
        cout << result[i] << " ";
    }
    cout << endl;

    return 0;
}