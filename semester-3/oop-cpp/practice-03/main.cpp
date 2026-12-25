#include <iostream>
#include <string>
using namespace std;

class student {
private:
    string name = "";
    int yearofstudy = 0;
    float averagenote = 0;
public:
    student() {
        name = "Іванов";
        yearofstudy = 1;
        averagenote = 4.0f;
    }
    student(string n) {
        name = n;
        yearofstudy = 1;
        averagenote = 4.0f;
    }
    student(string n, int y) {
        name = n;
        yearofstudy = y;
        averagenote = 4.0f;
    }
    student(string n, int y, float a) {
        name = n;
        yearofstudy = y;
        averagenote = a;
    }
    student(int y) {
        name = "Іванов";
        yearofstudy = y;
        averagenote = 4.0f;
    }
    student(float a) {
        name = "Іванов";
        yearofstudy = 1;
        averagenote = a;
    }
    student(int y, float a) {
        name = "Іванов";
        yearofstudy = y;
        averagenote = a;
    }
    student(const student& ob) {
        this->name = ob.name;
        this->yearofstudy = ob.yearofstudy;
        this->averagenote = ob.averagenote;
    }
    void print() const {
        cout << "Ім'я: " << name << endl;
        cout << "Рік навчання: " << yearofstudy << endl;
        cout << "Середній бал: " << averagenote << endl << endl;
    }
    void print(const string& fil_name) const {
        if (name == fil_name) {
            cout << "Збіг по імені" << endl;
            cout << "Ім'я: " << name << endl;
            cout << "Рік навчання: " << yearofstudy << endl;
            cout << "Середній бал: " << averagenote << endl << endl;
        }
    }
    void print(int y) const {
        if (yearofstudy == y) {
            cout << "Збіг по року навчання" << endl;
            cout << "Ім'я: " << name << endl;
            cout << "Рік навчання: " << yearofstudy << endl;
            cout << "Середній бал: " << averagenote << endl << endl;
        }
    }
    int print(float minGrade) const {
        if (averagenote >= minGrade) {
            cout << "Ім'я: " << name << endl;
            cout << "Рік навчання: " << yearofstudy << endl;
            cout << "Середній бал: " << averagenote << endl << endl;
            return 1;
        }
        return 0;
    }
};

int main() {
    student sidorenko2("Сидоренко", 2);

    student *students = new student[5];
    students[0] = student();
    students[1] = student("Шевченко");
    students[2] = student("Сидоренко", 2);
    students[3] = student(sidorenko2);
    students[4] = student("Коваленко", 3, 4.8f);



    // student students[] = {
    //     student(),
    //     student("Шевченко"),
    //     student("Сидоренко", 2),
    //     student(sidorenko2),
    //     student("Коваленко", 3, 4.8f)
    // };

    cout << "Усі студенти" << endl;
    for (int i = 0; i < 5; i++) {
        students[i].print();
    }
    cout << "Тільки Іванови" << endl;
    for (int i = 0; i < 5; i++) {
        students[i].print("Іванов");
    }
    cout << "Студенти 2-го року" << endl;
    for (int i = 0; i < 5; i++) {
        students[i].print(2);
    }
    cout << "Студенти з балом >= 4.5" << endl;
    int count = 0;
    for (int i = 0; i < 5; i++) {
        count += students[i].print(4.5f);
    }
    cout << "Знайдено студентів: " << count << endl;

    delete[] students;

    return 0;



}