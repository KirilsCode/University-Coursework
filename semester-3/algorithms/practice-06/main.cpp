#include <iostream>
#include <string>
#include <algorithm>
using namespace std;



struct Node {
    int key;
    Node* left;
    Node* right;
    int height;

    Node(int k) {
        key = k;
        left = nullptr;
        right = nullptr;
        height = 1;
    }
};

class AVLTree {
private:
    Node* root;

    //фунція для отримання висоти вузла
    int getHeight(Node* node) {
        if (node == nullptr)
        {
            return 0;
        }
        else
        {
            return node->height;
        }
    }

    //фунція для отримання баланс-фактор (різниця висот лівого і правого піддерева)
    int getBalance(Node* node) {
        if (node == nullptr)
        {
            return 0;
        }
        else
        {
            return getHeight(node->left) - getHeight(node->right);
        }
    }

    //фунція для оновлення висоти вузла після вставки або видалення
    void updateHeight(Node* node) {
        if (node != nullptr)
        {
            node->height = 1 + max(getHeight(node->left), getHeight(node->right));
        }
    }

    //фунція для права ротації — для балансування (Left-Left випадок)
    Node* rotateRight(Node* node) {
        Node* newRoot = node->left;
        node->left = newRoot->right;
        newRoot->right = node;

        updateHeight(node);
        updateHeight(newRoot);

        return newRoot;
    }

    //фунція для лівої ротація — для балансування (Right-Right випадок)
    Node* rotateLeft(Node* node) {
        Node* newRoot = node->right;
        node->right = newRoot->left;
        newRoot->left = node;

        updateHeight(node);
        updateHeight(newRoot);

        return newRoot;
    }

    //insert(int key) - функція для вставки елемента з автоматичним балансуванням
    Node* insertNode(Node* node, int key) {
        if (node == nullptr)
        {
            return new Node(key);
        }

        if (key < node->key)
        {
            node->left = insertNode(node->left, key);
        }
        else if (key > node->key)
        {
            node->right = insertNode(node->right, key);
        }
        else
        {
            return node;
        }

        updateHeight(node);
        int balance = getBalance(node);

        if (balance > 1 && key < node->left->key)
        {
            return rotateRight(node);
        }

        if (balance < -1 && key > node->right->key)
        {
            return rotateLeft(node);
        }

        if (balance > 1 && key > node->left->key)
        {
            node->left = rotateLeft(node->left);
            return rotateRight(node);
        }

        if (balance < -1 && key < node->right->key)
        {
            node->right = rotateRight(node->right);
            return rotateLeft(node);
        }

        return node;
    }

    //функція для знахождення вузла з мінімальним значенням ключа
    Node* findMin(Node* node) {
        while (node->left != nullptr)
        {
            node = node->left;
        }
        return node;
    }

    //delete(int key) - функція для видалення елемента з балансуванням
    Node* deleteNode(Node* node, int key) {
        if (node == nullptr)
        {
            return nullptr;
        }

        if (key < node->key)
        {
            node->left = deleteNode(node->left, key);
        }
        else if (key > node->key)
        {
            node->right = deleteNode(node->right, key);
        }
        else
        {
            //вузол знайдено

            //випадок 1: немає дітей
            if (node->left == nullptr && node->right == nullptr)
            {
                delete node;
                return nullptr;
            }

            //випадок 2: одна дитина
            if (node->left == nullptr)
            {
                Node* temp = node->right;
                delete node;
                return temp;
            }

            if (node->right == nullptr)
            {
                Node* temp = node->left;
                delete node;
                return temp;
            }

            //випадок 3: дві дитини
            Node* minRight = findMin(node->right);
            node->key = minRight->key;
            node->right = deleteNode(node->right, minRight->key);
        }

        if (node == nullptr)
        {
            return nullptr;
        }

        updateHeight(node);
        int balance = getBalance(node);

        //балансування після видалення
        if (balance > 1 && getBalance(node->left) >= 0)
        {
            return rotateRight(node);
        }

        if (balance > 1 && getBalance(node->left) < 0)
        {
            node->left = rotateLeft(node->left);
            return rotateRight(node);
        }

        if (balance < -1 && getBalance(node->right) <= 0)
        {
            return rotateLeft(node);
        }

        if (balance < -1 && getBalance(node->right) > 0)
        {
            node->right = rotateRight(node->right);
            return rotateLeft(node);
        }

        return node;
    }

    //search(int key) - фунція для пошуку елемента (повертає true або false)
    bool searchNode(Node* node, int key) {
        if (node == nullptr)
        {
            return false;
        }

        if (key == node->key)
        {
            return true;
        }
        else if (key < node->key)
        {
            return searchNode(node->left, key);
        }
        else
        {
            return searchNode(node->right, key);
        }
    }

    //фунція для пошуку найближчого значення до заданого
    Node* findClosestNode(Node* node, int target, Node* closest) {
        if (node == nullptr) {
            return closest;
        }

        //оновлюємо найближчий вузол, якщо поточний ближче
        if (closest == nullptr ||
            abs(node->key - target) < abs(closest->key - target)) {
            closest = node;
        }

        //рухаємося по дереву
        if (target < node->key) {
            return findClosestNode(node->left, target, closest);
        } else if (target > node->key) {
            return findClosestNode(node->right, target, closest);
        } else {
            return closest; //знайшли точну відповідність
        }
    }

    //printInOrder() - фунція для прямого (in-order) обходу дерева
    void inOrder(Node* node) {
        if (node == nullptr)
        {
            return;
        }

        inOrder(node->left);
        cout << node->key << " ";
        inOrder(node->right);
    }

    //функція для очистки дерева
    void clear(Node* node) {
        if (node == nullptr)
        {
            return;
        }

        clear(node->left);
        clear(node->right);
        delete node;
    }

public:
    AVLTree() {
        root = nullptr;
    }

    ~AVLTree() {
        clear(root);
    }

    void insert(int key) {
        root = insertNode(root, key);
    }

    void deleteKey(int key) {
        root = deleteNode(root, key);
    }

    bool search(int key) {
        return searchNode(root, key);
    }

    //фунція для пошуку найближчого значення
    int findClosest(int target) {
        if (root == nullptr) {
            return -1; //дерево порожнє
        }

        Node* closest = findClosestNode(root, target, nullptr);
        return closest != nullptr ? closest->key : -1;
    }

    void printInOrder() {
        if (root == nullptr)
        {
            cout << "(порожньо)" << endl;
            return;
        }

        inOrder(root);
        cout << endl;
    }

    //перевірка чи дерево порожнє
    bool isEmpty() {
        return root == nullptr;
    }
};





class Product {
public:
    string name;
    int price;

    Product() : name(""), price(0) {}

    Product(string n, int p) : name(n), price(p) {}

    void print() const {
        cout << name << " - " << price << " грн";
    }
};


class ProductCatalog {
private:
    AVLTree priceTree;
    Product products[100];
    int productCount;

    //фунція для знаходження товару за ціною в масиві
    int findProductIndexByPrice(int price) {
        for (int i = 0; i < productCount; i++) {
            if (products[i].price == price) {
                return i;
            }
        }
        return -1;
    }

public:
    ProductCatalog() : productCount(0) {}

    //додати товар
    void addProduct(string name, int price) {
        if (productCount >= 100) {
            cout << "Каталог переповнений!" << endl;
            return;
        }

        Product newProduct(name, price);
        products[productCount] = newProduct;
        productCount++;

        priceTree.insert(price);

        cout << "Додано: ";
        newProduct.print();
        cout << endl;
    }

    //знайти товар за точною ціною
    void findProductByPrice(int price) {
        if (priceTree.search(price)) {
            int index = findProductIndexByPrice(price);
            if (index != -1) {
                cout << "Знайдено товар за ціною " << price << " грн: ";
                products[index].print();
                cout << endl;
            }
        } else {
            cout << "Товар за ціною " << price << " грн не знайдено" << endl;
        }
    }

    //знайти найближчий товар за ціною
    void findClosestByPrice(int price) {
        if (priceTree.isEmpty()) {
            cout << "Каталог порожній" << endl;
            return;
        }

        int closestPrice = priceTree.findClosest(price);

        if (closestPrice != -1) {
            int index = findProductIndexByPrice(closestPrice);
            if (index != -1) {
                cout << "Найближчий товар до ціни " << price << " грн: ";
                products[index].print();
                cout << " (різниця: " << abs(closestPrice - price) << " грн)" << endl;
            }
        }
    }

    //printAllInOrder - вивести всі товари в порядку зростання ціни
    void printAllInOrder() {
        if (priceTree.isEmpty()) {
            cout << "Каталог порожній" << endl;
            return;
        }

        cout << "Товари в порядку зростання ціни:" << endl;

        //сортуємо товари за ціною (простий bubble sort)
        for (int i = 0; i < productCount - 1; i++) {
            for (int j = 0; j < productCount - i - 1; j++) {
                if (products[j].price > products[j + 1].price) {
                    Product temp = products[j];
                    products[j] = products[j + 1];
                    products[j + 1] = temp;
                }
            }
        }

        //виводимо відсортовані товари
        for (int i = 0; i < productCount; i++) {
            cout << "  ";
            products[i].print();
            cout << endl;
        }
    }
};



int main() {

    cout << "ЧАСТИНА 1: AVL ДЕРЕВО" << endl;


    AVLTree tree;

    int values[10] = {50, 25, 75, 10, 30, 60, 80, 5, 15, 27};
    for (int i = 0; i < 10; i++)
    {
        tree.insert(values[i]);
    }

    cout << "Дерево після вставок: ";
    tree.printInOrder();

    int q1 = 27;
    cout << "Пошук " << q1 << ": ";
    if (tree.search(q1))
    {
        cout << "знайдено" << endl;
    }
    else
    {
        cout << "не знайдено" << endl;
    }

    int q2 = 100;
    cout << "Пошук " << q2 << ": ";
    if (tree.search(q2))
    {
        cout << "знайдено" << endl;
    }
    else
    {
        cout << "не знайдено" << endl;
    }

    tree.deleteKey(25);
    cout << "Після видалення 25: ";
    tree.printInOrder();

    tree.deleteKey(50);
    cout << "Після видалення 50: ";
    tree.printInOrder();

    tree.insert(35);
    cout << "Після вставки 35: ";
    tree.printInOrder();

    cout << "\n" << endl;
    cout << "ЧАСТИНА 2: КАТАЛОГ ТОВАРІВ" << endl;


    ProductCatalog catalog;

    cout << "\n=== Додавання товарів ===" << endl;
    catalog.addProduct("Ноутбук", 25000);
    catalog.addProduct("Миша", 350);
    catalog.addProduct("Клавіатура", 1200);
    catalog.addProduct("Монітор", 8000);
    catalog.addProduct("Навушники", 1500);
    catalog.addProduct("Веб-камера", 2500);
    catalog.addProduct("Коврик для миші", 150);

    cout << "\nВиведення всіх товарів" << endl;
    catalog.printAllInOrder();

    cout << "\nПошук за точною ціною" << endl;
    catalog.findProductByPrice(1200);
    catalog.findProductByPrice(5000);

    cout << "\nПошук найближчого товару" << endl;
    catalog.findClosestByPrice(1000);
    catalog.findClosestByPrice(10000);
    catalog.findClosestByPrice(200);

    return 0;
}