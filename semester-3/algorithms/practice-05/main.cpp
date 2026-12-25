#include <iostream>
#include <string>
using namespace std;

class Student {
public:
    string name;
    float mark;
};

class Node {
public:
    Student data;
    Node* left;
    Node* right;
};

Node* createNode(string name, float mark) {
    Node* newNode = new Node();
    newNode->data.name = name;
    newNode->data.mark = mark;
    newNode->left = nullptr;
    newNode->right = nullptr;
    return newNode;
}

Node* insert(Node* root, Student stud) {
    if (!root) {
        root = new Node{stud, nullptr, nullptr};
        return root;
    }
    if (stud.mark < root->data.mark)
        root->right = insert(root->right, stud); // менші вправо
    else
        root->left = insert(root->left, stud);   // більші вліво
    return root;
}

void InorderTraversal(Node* root) {
    if (!root) return;
    InorderTraversal(root->left);
    cout << root->data.name << " — " << root->data.mark << endl;
    InorderTraversal(root->right);
}

Node* search(Node* root, float mark) {
    if (!root) return nullptr;
    if (root->data.mark == mark) return root;

    if (mark < root->data.mark)
        return search(root->right, mark); // менші вправо
    else
        return search(root->left, mark);  // більші вліво
}

//якщо дзеркальне дерево, то треба брати МАКСИМУМ з ЛІВОГО піддерева
Node* maxRoot(Node* root) {
    while (root && root->right)
        root = root->right;
    return root;
}

Node* deleteRoot(Node* root, float mark) {
    if (!root) return nullptr;

    if (mark < root->data.mark) {
        // менші вправо
        root->right = deleteRoot(root->right, mark);
    }
    else if (mark > root->data.mark) {
        // більші/рівні вліво
        root->left = deleteRoot(root->left, mark);
    }
    else {
        // 0 дітей
        if (!root->left && !root->right) {
            delete root;
            return nullptr;
        }
        // 1 дитина
        else if (!root->left) {
            Node* temp = root->right;
            delete root;
            return temp;
        }
        else if (!root->right) {
            Node* temp = root->left;
            delete root;
            return temp;
        }
        // 2 дитини: замінюємо МАКСИМУМОМ з ЛІВОГО піддерева
        Node* temp = maxRoot(root->left);
        root->data = temp->data;
        root->left = deleteRoot(root->left, temp->data.mark);
    }
    return root;
}

void printLessBal(Node* root, float value) {
    if (!root) return;
    if (root->data.mark < value)
        cout << root->data.name << "  " << root->data.mark << endl;

    printLessBal(root->left, value);
    printLessBal(root->right, value);
}

int main() {
    Node* root = nullptr;
    Student s1 = {"Student 1", 93};
    Student s2 = {"Ольга", 82};
    Student s3 = {"Євген", 75};
    Student s4 = {"Марина", 81};
    Student s5 = {"Максим", 63};

    root = insert(root, s1);
    root = insert(root, s2);
    root = insert(root, s3);
    root = insert(root, s4);
    root = insert(root, s5);

    cout << "Список студентів:" << endl;
    InorderTraversal(root);

    cout << "\nПошук за оцінкою:" << endl;
    Node* found = search(root, 82);
    if (found)
        cout << found->data.name << " — " << found->data.mark << endl;
    else
        cout << "Не знайдено" << endl;

    cout << "\nВидалення студента з оцінкою 82" << endl;
    root = deleteRoot(root, 82);

    cout << "Після видалення:" << endl;
    InorderTraversal(root);

    cout << "\nСтуденти з балом меншим ніж 85:" << endl;
    printLessBal(root, 85);

    return 0;
}