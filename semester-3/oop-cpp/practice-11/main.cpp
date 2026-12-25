#include <iostream>
#include <cmath>
using namespace std;
/* 11 Реалізувати клас Window за допомогою класу Rectangle двома способами
 * (закрите спадкування, композиція). Забезпечити інтерфейс для переміщення вікна
 * в задану точку, обчислення площі та інших характеристик.
 */



class Rectangle {
protected:
    double x1, y1;
    double x2, y2;
public:
    Rectangle(double x1_ = 0, double y1_ = 0, double x2_ = 1, double y2_ = 1)
        : x1(x1_), y1(y1_), x2(x2_), y2(y2_) {}

    double width() const { return fabs(x2 - x1); }
    double height() const { return fabs(y2 - y1); }

    double area() const { return width() * height(); }
    double perimeter() const { return 2 * (width() + height()); }

    void moveTo(double newX1, double newY1) {
        double w = width();
        double h = height();
        x1 = newX1;
        y1 = newY1;
        x2 = x1 + w;
        y2 = y1 + h;
    }
    void print() const {
        cout << "Rectangle"  << x1  << y1 << x2 << y2 << endl;
    }
};
// закрите
class Window : private Rectangle {
    string name;
    public:
    Window(string name1, double x1, double y1, double w1, double h1)
        : Rectangle(x1, y1, w1, h1), name(name1) {}

    void moveTo(double newX, double newY) {
        Rectangle::moveTo(newX, newY);
    }

    double getArea() const { return area(); }

    void show() const {
        cout << "window " << name << "\n";
        print();
        cout << "area: " << area() << "\n";
    }
};
// композиція
class Window2 {
    Rectangle rect;
    Rectangle rect2 ;
    string name;

    public:
    Window2(string name_, double x1, double y1, double x2, double y2)
        : rect2(x1, y1, x2, y2), name(name_) , rect(rect2) {}




    void moveTo(double newX, double newY) {
        rect.moveTo(newX, newY);
    }
    double getArea() const { return rect.area(); }

    void show() const {
        cout << "window " << name << "\n ";
        rect.print();
        cout << "area: " << rect.area() << "\n";
    }
};

int main() {


    Window w1("window1", 10, 10, 200, 150);
    w1.show();
    w1.moveTo(50, 50);
    w1.show();

    cout << "\n";


    Window2 w2("window 2", 5, 5, 100, 100);
    w2.show();
    w2.moveTo(20, 30);
    w2.show();

    Window w3("window 3", 10, 10, 200, 150);
    return 0;
}