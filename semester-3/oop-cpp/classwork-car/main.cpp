#include <iostream>
#include <string>
using namespace std;

class Car {
    private:
        string name = "";
        int year_realese = 0;
        int max_speed = 0;
    public:
        void setname(const string& n) {
            this -> name = n;
        }

        void setyearrelease(int y) {
            this -> year_realese = y;
        }

        void setmaxspeed(int s) {
            this -> max_speed = s;
        }

        string getname() {
            return name;
        }

        int getyearrelease() {
            return year_realese;
        }

        int getMaxSpeed() {
            return max_speed;
        }

        void print() {
            cout << "Name of car: " << name << endl;
            cout << "Year realese: " << year_realese << endl;
            cout << "Maxspeed: " << max_speed << endl;

        }

        Car(string n, int y, int s) {
            name = n;
            year_realese = y;
            max_speed = s;
        }

        Car(string n, int y) {
                name = n;
                year_realese = y;

            }

        Car(string n) {
            name = n;
        }

        Car() {

            }

        Car (const Car &ob) {
            this->name = ob.name;
            this->year_realese = ob.year_realese;
            this->max_speed = ob.max_speed;
        }



};

int main() {

    // Car car1("Porsche", 2025, 300);
    // car1.print();

    Car car2;
    Car car3("n");
    Car car4("n" , 2006);
    Car car5("n" , 2020 , 200);

    Car car6(car5);


    car2.print();
    cout<<endl;
    car3.print();
    cout<<endl;
    car4.print();
    cout<<endl;
    car5.print();
    cout<<endl;
    car6.print();



    // car2.setname("Porsche");
    // car2.setmaxspeed(300);
    // car2.setyearrelease(2025);
    // car2.print();



}