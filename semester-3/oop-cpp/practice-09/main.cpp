#include <iostream>
#include <cmath>
using namespace std;

class Figure {
public:
    virtual float area () = 0;
    virtual float perimetr() = 0;
    virtual ~Figure() {}
};

class Rectangle : public Figure {
    float width, height;
public:
    Rectangle (float w, float h) : width(w), height(h) {}
    Rectangle (const Rectangle &r) : width(r.width), height(r.height) {}

    float area () override {
        return width * height;
    }
    float perimetr() override {
        return 2 * (width + height);
    }

    void print() {
        cout << "Ширина: " << width << ", Висота: " << height << endl;
    }
};

class Square : public Rectangle {
public:
    Square (float a) : Rectangle (a, a) {}
    Square() : Rectangle(1, 1) {}
    Square(const Square &s) : Rectangle(s) {}

    void print() {
        cout << "Сторона квадрату: " << perimetr() / 4 << endl;
    }
};

class Circle : public Figure {
    float radius;
public:
    Circle (float r) : radius(r) {}
    float area () override {
        return radius * radius * 3.14;
    }
    float perimetr() override {
        return 2 * 3.14 * radius;
    }
};

class Triangle : public Figure {
    float a, b, c;
public:
    Triangle (float a, float b, float c) : a(a), b(b), c(c) {}
    float perimetr() override {
        return a + b + c;
    }
    float area () override {
        float p2 = perimetr() / 2;
        return sqrt(p2*(p2-a)*(p2-b)*(p2-c));
    }
};


// int main() {
//     Figure* figure[6];
//     figure[0] = new Rectangle(3, 5);
//     figure[1] = new Circle(5);
//     figure[2] = new Triangle(3, 4, 5);
//     figure[3] = new Square(10);
//     figure[4] = new Rectangle(7,10);
//     figure[5] = new Square();
//
//     for (int i = 0; i < 6; i++) {
//         cout << "Area " << figure[i]->area() << " Perimeter "
//         << figure[i]->perimetr() << endl;
//
//         figure[i]->print();
//     }
//
//     for (int i = 0; i < 6; i++) delete figure[i];
//     return 0;
// }


int main() {
    Figure* figure[4];
    figure[0] = new Rectangle(3, 5);
    figure[1] = new Circle(5);
    figure[2] = new Triangle(3, 4, 5);
    figure[3] = new Square(10);

    for (int i = 0; i < 4; i++) {
        cout << "Area " << figure[i]->area() << " Perimeter "
        << figure[i]->perimetr() << endl;
    }


    cout << "Не віртуальні ф-ції:\n";
    Rectangle rectangle(4, 6);
    Rectangle rectangle2 = rectangle;


    rectangle.print();

    Square square(8);
    Square square2 = square;
    square.print();

    Square square3;
    square3.print();

    for (int i = 0; i < 4; i++) delete figure[i];
    return 0;
}
