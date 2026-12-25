// Розробити клас прямокутник, задати розумну поведінку та
// протестувати на об'єктах класу,
// покажчиках на об'єкт класу, масиві об'єктів.


#include <iostream>
using namespace std;

class figure_p {
    private:
        int wt = 0;
        int ht = 0;

    public:
        int get_weight() {return wt;}
        int get_height() {return ht;}
        void set_weight(int w) {this->wt = w;}
        void set_height(int h) {this->ht = h;}

    int perimeter() {
            int per;
            per = 2 * (wt + ht);
            return per;
        }
    int area() {
            int area;
            area = wt * ht;
            return area;
        }

    void print() {
            cout << "Ширина: " << wt << endl;
            cout << "Довжина: " << ht << endl;
            cout << "Площа: " << area() << endl;
            cout << "Переметр: "<< perimeter() << endl;

        }

    figure_p() {
            wt = 1;
            ht = 1;
        }

    figure_p(int w, int h) {
            wt = w;
            ht = h;
    }

    figure_p(const figure_p& p) {
            this->wt = p.wt;
            this->ht = p.ht;
        }

};

int main() {

    // figure_p figure(15 , 20);
    // figure.perimeter();
    // figure.area();
    // figure.print();

    cout<<"Варіант перший"<<endl;
    figure_p f1(12 , 22);
    f1.print();

    cout<<endl;

    cout<<"Варіант другий"<<endl;
    figure_p* f2 = new figure_p(2,5);
    f2->print();
    delete f2;

    cout<<endl;

    cout<<"Варіант третій"<<endl;
    figure_p array[2] = {
        figure_p(21,5),
        figure_p(2,15)
    };
    for (int i = 0; i < 2; i++) {
        cout << "Прямокутник" << i+1<<endl;
        array[i].print();
        cout<<endl;
    }

    cout<<"копія f1"<<endl;
    figure_p f3(f1);
    f3.print();
    return 0;
}

