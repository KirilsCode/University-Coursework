#include <iostream>
using namespace std;


class Node {
public:
    int value;
    Node* prev;
    Node* next;

    //constructor for the convenience
    Node(int value) {
        this->value = value;
        prev = nullptr;
        next = nullptr;
    }
};

//create doubly-linked list
void createList(Node*& head, Node*& tail,int &count) {
    //clean up two pointers in case they are pointing at something already
    head = nullptr;
    tail = nullptr;

    int value;
    cout << "Введіть перше число: ";
    cin >> value;
    //if we haven't entered anything for head - exit
    if (!value) {
        return;
    }
    head = new Node(value);
    Node* cur = head;
    count = 1;

    cout << "Введіть число: ";
    cin >> value;

    //now we create next node, point its prev pointer to out current node and our cur's next pointer to it.
    // Then we can move cur to this next node to repeat
    while (value) {
        Node* temp = new Node(value);
        temp->prev = cur;
        cur->next = temp;
        cur = cur->next;
        cout << "Введіть число: ";
        cin >> value;
        count++;
    }
    tail = cur;
}

//print doubly-linked-list(from head to tail)
void printListStartWithHead(Node* head) {
    Node* cur = head;
    while (cur != nullptr) {
        //do not forget to access node's value, not the node itself:
        // otherwise it will just print the address of the node
        cout << cur->value << " ";
        cur = cur->next;
    }
}

//TODO: write deleteNode(...)
void deleteNode(Node*& head, Node*& tail, int value, int& count) {
    Node* cur = head;

    while (cur != nullptr && cur->value != value) {
        cur = cur->next;
    }

    if (cur == nullptr) {
        return;
    }
    if (cur == head) {
        head = head->next;
        if (head != nullptr) {
            head->prev = nullptr;
        }
        else {
            tail = nullptr;
        }
    }
    else if (cur == tail) {
        tail = cur->prev;
        tail->next = nullptr;
    }
    else {
        cur->prev->next = cur->next;
        cur->next->prev = cur->prev;
    }
    delete cur;
    count--;
}

//TODO: write insertBefore(...)
void insertBefore(Node*& head, Node*& tail, int value, int Newvalue, int& count)  {
    Node* cur = head;
    while (cur != nullptr && cur->value != value) {
        cur = cur->next;
    }
    if (cur == nullptr) {

        return;
    }

    Node* node = new Node(Newvalue);
    node->next = cur;
    node->prev = cur->prev;

    if (cur == head) {
        head = node;
    }
    else {
        cur->prev->next = node;
    }
    cur->prev = node;
    count++;
}

//TODO: write insertAfter(...)
void insertAfter(Node*& head, Node*& tail, int value, int Newvalue, int& count) {
    Node* cur = head;

    while (cur != nullptr && cur->value != value) { //and
        cur = cur->next;
    }
    if (cur == nullptr) {
        return;
    }

    Node* node = new Node(Newvalue);
    node->prev = cur;
    node->next = cur->next;

    if (cur->next != nullptr) {
        cur->next->prev = node;
    }
    else {
        tail = node;
    }
    cur->next = node;
    count++;
}

//TODO: write isSymmetric(Node* head)
void isSymmetric(Node* head, Node* tail, int count) {
    if (head == nullptr || count == 0) { //or
        cout << "Список порожній" << endl;
        return;
    }

    Node* cur = head;
    Node* end = tail;

    int r = count / 2;
    for (int i = 0; i < r; i++) {
        if (cur->value == end->value) {
            cur = cur->next;
            end = end->prev;
        }
        else {
            cout << "Не симетричний" << endl;
            return;
        }
    }
    cout << "Симетричний" << endl;
}

int main()
{
    Node* head = nullptr;
    Node* tail = nullptr;
    int count = 0;
    int choice;
    int value, newvalue;

    createList(head, tail, count);

    do {
        cout << "\nПоточний список: ";
        printListStartWithHead(head);
        cout << endl;

        cout << "\nМеню:\n";
        cout << "1. Перевірити на симетричність\n";
        cout << "2. Вставити після елемента\n";
        cout << "3. Вставити перед елементом\n";
        cout << "4. Видалити елемент\n";
        cout << "5. Вивести список\n";
        cout << "0. Вийти\n";
        cout << "Ваш вибір: ";
        cin >> choice;

        switch (choice) {
        case 1:
            isSymmetric(head, tail, count);
            break;
        case 2:
            cout << "Введіть число для вставки після: ";
            cin >> value;
            cout << "Введіть нове число: ";
            cin >> newvalue;
            insertAfter(head, tail, value, newvalue, count);
            break;
        case 3:
            cout << "Введіть число для вставки до: ";
            cin >> value;
            cout << "Введіть нове число: ";
            cin >> newvalue;
            insertBefore(head, tail, value, newvalue, count);
            break;
        case 4:
            cout << "Введіть для видалення: ";
            cin >> value;
            deleteNode(head, tail, value, count);
            break;
        case 5:
            cout << "Список: ";
            printListStartWithHead(head);
            cout << endl;
            break;
        case 0:
            cout << "Вихід.\n";
            break;
        default:
            cout << "Невірний вибір.\n";
        }
    } while (choice != 0);
}