#include <iostream>
using namespace std;

class Node {
public:
    int value;
    Node* next;
};


Node* enterspisok() {
    int value;
    cout << "Елемент (0 = стоп): ";
    cin >> value;
    if (value == 0) return nullptr;

    Node* newNode = new Node;
    newNode->value = value;
    newNode->next = enterspisok();
    return newNode;
}


void printSpisor(Node* head) {
    if (!head) return;
    cout << head->value << " ";
    printSpisor(head->next);
}


void vstavkaposle(Node* cur, int k, int newValue) {
    if (!cur) {
        cout << k << "Елемент не знайдено" << endl;
        return;
    }
    if (cur->value == k) {
        Node* newNode = new Node;
        newNode->value = newValue;
        newNode->next = cur->next;
        cur->next = newNode;
        return;
    }
    vstavkaposle(cur->next, k, newValue);
}


Node* vstavkapered(Node* head, int k, int newValue) {
    if (!head) return nullptr;
    if (head->value == k) {
        Node* newNode = new Node;
        newNode->value = newValue;
        newNode->next = head;
        return newNode;
    }
    head->next = vstavkapered(head->next, k, newValue);
    return head;
}

Node* deleteBefore(Node* head, int k) {
    if (!head) return nullptr;
    if (head->next && head->next->value == k) {
        Node* temp = head;
        head = head->next;
        delete temp;
        return head;
    }
    head->next = deleteBefore(head->next, k);
    return head;
}

int main() {
    Node* head = enterspisok();
    cout << "Зв.язний список: ";
    printSpisor(head);
    cout << endl;

    int x;
    cout << "Додати елемент: (після = 1) (перед = 2) (видалити елемент перед = 3) або (не додавати = 0) " << endl;
    cin >> x;

    if (x == 1) {
        int t = 0;
        cout << "Після якого елементу додавати: ";
        cin >> t;

        int p = 0;
        cout << "Яке саме число додавати: ";
        cin >> p;

        vstavkaposle(head, t, p);
        cout << "Новий зв.язний список: ";
        printSpisor(head);
        cout << endl;
    }
    else if (x == 2) {
        int t = 0;
        cout << "Перед яким елементом додавати: ";
        cin >> t;

        int p = 0;
        cout << "Яке саме число додавати: ";
        cin >> p;

        head = vstavkapered(head, t, p);
        cout << "Новий зв.язний список: ";
        printSpisor(head);
        cout << endl;
    }

    else if (x == 3) {
        int y;
        cout << "Видалити елемент перед яким значенням? ";
        cin >> y;

        head = deleteBefore(head, y);
        cout << "Після видалення: ";
        printSpisor(head);
        cout << endl;
    }
    else if (x == 0) {
        return 0;
    }

    return 0;
}