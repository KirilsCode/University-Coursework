#include <cmath>
#include <iostream>
using namespace std;

class Vector {
    int n;
    float *arr;

public:
    Vector() {
        n = 0;
        arr = nullptr;
    }



    Vector(int size) {
        n = size;
        arr = new float[n];
        for (int i = 0; i < n; i++) {
            arr[i] = 0;
        }
    }

    Vector(const Vector &other) {
        n = other.n;
        arr = new float[n];
        for (int i = 0; i < n; i++) {
            arr[i] = other.arr[i];
        }
    }

    ~Vector() {
        delete[] arr;
    }

    void setElement(int index, float value) {
        if (index >= 0 && index < n) {
            arr[index] = value;
        } else {
            cout << "Неправильний індекс" << endl;
        }
    }

    float getElement(int index) {
        if (index >= 0 && index < n) {
            return arr[index];
        } else {
            cout << "Неправильний індекс" << endl;
            return 0;
        }
    }

    void input() {
        cout << "Введіть числа: ";
        for (int i = 0; i < n; i++) {
            cin >> arr[i];
        }
    }

    void output() {
        cout << "Елементи: ";
        for (int i = 0; i < n; i++) {
            cout << arr[i] << " ";
        }
        cout << endl;
    }

    float lengthOfVector() const {
        float sum = 0;
        for (int i = 0; i < n; i++) {
            sum += arr[i] * arr[i];
        }
        return sqrt(sum);
    }
};

float vectorLength(const Vector& v) {
    return v.lengthOfVector();
}

int main() {
    cout << "Test 1:" << endl;
    Vector v1(3);
    v1.input();
    v1.output();
    cout << "Довжина: " << vectorLength(v1) << endl;

    cout << "Після зміни:" << endl;
    v1.setElement(1, 11);
    v1.output();

    cout << "\nTest 2 (копія):" << endl;
    Vector vCopy = v1;
    vCopy.output();
    cout << "Довжина: " << vectorLength(vCopy) << endl;

    cout << "\nTest 3 (new):" << endl;
    Vector* v2 = new Vector(4);
    v2->input();
    v2->output();
    cout << "Довжина: " << vectorLength(*v2) << endl;
    delete v2;

    cout << "\nTest 4 (масив):" << endl;
    Vector vArray[2] = {Vector(2), Vector(3)};
    for (int i = 0; i < 2; i++) {
        cout << "v" << i + 1 << ":" << endl;
        vArray[i].input();
        vArray[i].output();
        cout << "Довжина: " << vectorLength(vArray[i]) << endl;
    }

    return 0;
}