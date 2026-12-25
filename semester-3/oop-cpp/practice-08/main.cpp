#include <iostream>
using namespace std;

class Point {
protected:
    int x;
    int y;
public:
    Point(int x = 0, int y = 0) : x(x), y(y) {}

    virtual void show() {
        cout << "x: " << x << ", y: " << y << endl;
    }
};

class koordZPoint : public Point{
    int z;
public:
    koordZPoint(int x = 0, int y = 0, int z = 0)
        : Point(x, y), z(z) {}

    void show() override {
        cout << "x1: " << x << ", y1: " << y << ", z1: " << z << endl;
    }
};

int main() {
    Point* sp = new koordZPoint(1, 2, 3);
    sp->show();


    Point* p = new Point(4, 5);
    p->show();

    delete sp;
    delete p;
    return 0;
}

