#include <iostream>
using namespace std;


class Node {
    public:
    int value;
    Node* next;
};


Node* enterspisok() {
    int count;
    cout << "Уведіть к-сть елементів: ";
    cin >> count;

    Node* head = nullptr;
    Node* current = nullptr;
    int i = 0;

    while (i < count){
        int value;
        cout << "Елемент №" << i + 1 << ": ";
        cin >> value;
        Node* newNode = new Node();
        newNode->value = value;
        newNode->next = nullptr;

        if (head == nullptr) {
            head = newNode;
            current = newNode;
        }
        else {
            current->next = newNode;
            current = newNode;
        }
        i++;
    }
    return head;
}


void vstavkaposle(Node*& head , int k , int newValue) {
    Node* current = head;
    while (current != nullptr) {
        if (current->value == k) {
            Node* newNode = new Node();
            newNode->value = newValue;
            newNode->next = current->next;
            current->next = newNode;
            return;
        }
        current = current->next;
    }
    cout << "Елем. не знайдено";
}


void vstavkapered(Node*& head, int k, int newValue) {
    if (head == nullptr) return;

    if (head->value == k) {
        Node* newNode = new Node();
        newNode->value = newValue;
        newNode->next = head;
        head = newNode;
        return;
    }

    Node* prev = head;
    Node* current = head->next;

    while (current != nullptr) {
        if (current->value == k) {
            Node* newNode = new Node();
            newNode->value = newValue;
            newNode->next = current;
            prev->next = newNode;
            return;
        }
        prev = current;
        current = current->next;
    }
    cout << "Елем. не знайдено" << endl;
}

// Функція для виводу списку у консоль
void printSpisor(Node* head) {
    Node* current = head;
    while (current != nullptr) {
        cout << current->value << " ";
        current = current->next;
    }
    cout << endl;
}
        

int main() {
    Node* head = enterspisok();
    cout << "Зв.язний список: ";
    printSpisor(head);


    int x;
    cout << "Додати елемент: (після = 1) (перед = 2) або (не додавати = 0) " << " " << endl;
    cin >> x;
    if (x == 1) {
        int t = 0;
        cout << "Після якого елементу додавати: ";
        cin >> t;

        int p = 0;
        cout << "Яке саме число додавати: )";
        cin >> p;

        vstavkaposle(head, t, p);
        cout << "Новий зв.язний список: ";
        printSpisor(head);

    }

    else if (x == 2) {
        int t = 0;
        cout << "Перед яким елементом додавати: ";
        cin >> t;

        int p = 0;
        cout << "Яке саме число додавати: ";
        cin >> p;

        vstavkapered(head, t, p);
        cout << "Новий зв.язний список: ";
        printSpisor(head);
    }
    else if (x == 0) {
        return 0;
    }
    return 0;
}

