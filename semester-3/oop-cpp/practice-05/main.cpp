#include <iostream>
#include <string>
using namespace std;

class Available {
private:
    int quantity;
    double price;
    int stock;

public:
    Available() {
        quantity = 0;
        price = 0.0;
        stock = 0;
    }

    Available(int q, double p, int s) {
        quantity = q;
        price = p;
        stock = s;
    }


    int getQuantity() const { return quantity; }
    double getPrice() const { return price; }
    int getStock() const { return stock; }


    void setQuantity(int q) { quantity = q; }
    void setPrice(double p) { price = p; }
    void setStock(int s) { stock = s; }
};

class Product {
private:
    Available available;
    string article;
    string title;

public:
    Product(const string& art, const string& t, double p, int s) {
        article = art;
        title = t;
        available = Available(1, p, s);
    }

    Product() {
        article = "";
        title = "";
        available = Available();
    }

    void setProduct(const string& art, const string& t, double p, int s) {
        article = art;
        title = t;
        available.setPrice(p);
        available.setStock(s);
    }

    string getArticle() const {
        return article;
    }

    string getTitle() const {
        return title;
    }

    double getPrice() const {
        return available.getPrice();
    }

    int getStock() const {
        return available.getStock();
    }

    void printProduct() const {
        cout << "Артикул: " << article << endl;
        cout << "Назва: " << title << endl;
        cout << "Ціна: " << available.getPrice() << endl;
        cout << "Кількість: " << available.getStock() << endl;
    }
};

void search(Product arr[], int n, const string& art) {
    for (int i = 0; i < n; i++) {
        if (arr[i].getArticle() == art) {
            cout << "\nЗнайдено товар:\n";
            arr[i].printProduct();
            return;
        }
    }
    cout << "Товар з артикулом " << art << " не знайдено.\n";
}

void inputProducts(Product arr[], int n) {
    cin.ignore();
    for (int i = 0; i < n; i++) {
        cout << "\nТовар №" << i + 1 << endl;
        string art, t;
        double p;
        int s;

        cout << "Введіть артикул: ";
        getline(cin, art);

        cout << "Введіть назву: ";
        getline(cin, t);

        cout << "Введіть ціну: ";
        cin >> p;

        cout << "Введіть кількість на складі: ";
        cin >> s;

        cin.ignore();

        arr[i].setProduct(art, t, p, s);
    }
}

void searchByTitle(Product arr[], int n, const string& t) {
    bool found = false;
    for (int i = 0; i < n; i++) {
        if (arr[i].getTitle() == t) {
            cout << "\nЗнайдено товар:\n";
            arr[i].printProduct();
            found = true;
        }
    }
    if (!found) {
        cout << "Товар з назвою \"" << t << "\" не знайдено.\n";
    }
}

int main() {
    int n;
    cout << "Скільки товарів? ";
    cin >> n;

    Product* arr = new Product[n];

    inputProducts(arr, n);

    int choice;
    do {
        cout << "\nМЕНЮ\n";
        cout << "1. Вивести всі товари\n";
        cout << "2. Пошук за артикулом\n";
        cout << "3. Пошук за назвою\n";
        cout << "0. Вихід\n";
        cout << "Ваш вибір: ";
        cin >> choice;
        cin.ignore();

        switch (choice) {
            case 1:
                cout << "\nУсі товари:\n";
                for (int i = 0; i < n; i++) {
                    arr[i].printProduct();
                    cout << endl;
                }
                break;
            case 2: {
                string search_art;
                cout << "Введіть артикул для пошуку: ";
                getline(cin, search_art);
                search(arr, n, search_art);
                break;
            }
            case 3: {
                string search_title;
                cout << "Введіть назву для пошуку: ";
                getline(cin, search_title);
                searchByTitle(arr, n, search_title);
                break;
            }
            case 0:
                cout << "Вихід з програми.\n";
                break;
            default:
                cout << "Невірний вибір. Спробуйте ще раз.\n";
        }
    } while (choice != 0);

    delete[] arr;


    return 0;
}