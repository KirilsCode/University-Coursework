#include <iostream>
#include <string>
using namespace std;

class StringStorage {
protected:
    string data[100];
    int count;

public:
    StringStorage() : count(0) {}

    void add(string s) {
        if (count < 100) {
            data[count] = s;
            count++;
        }
    }

    void printAll() const {
        for (int i = 0; i < count; i++) {
            cout << i + 1 << ". " << data[i] << endl;
        }
    }
};







class Playlist1 : private StringStorage {
    string title;
public:
    Playlist1(string t) : title(t) {}

    void addSong(string s) {
        add(s);
    }

    void show() const {
        cout << "Playlist (Inherit): " << title << endl;
        printAll();
    }
};









class Playlist2 {
    StringStorage storage;
    string title;
public:
    Playlist2(string t) : title(t) {}

    void addSong(string s) {
        storage.add(s);
    }

    void show() const {
        cout << "Playlist (Comp): " << title << endl;
        storage.printAll();
    }
};

int main() {
    Playlist1 p1("Rock");
    p1.addSong("Numb");
    p1.addSong("In the End");
    p1.show();

    cout << endl;

    Playlist2 p2("Pop");
    p2.addSong("Toxic");
    p2.addSong("Umbrella");
    p2.show();

    return 0;
}