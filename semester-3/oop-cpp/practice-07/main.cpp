#include <iostream>
using namespace std;

class BankAccount {
private:
    float balance;
    static float totalBalance;
    static float percent;

public:
    BankAccount(float start = 0) {
        balance = start;
        totalBalance += start;
    }

    ~BankAccount() {
        totalBalance -= balance;
    }

    void deposit(float amount) {
        balance += amount;
        totalBalance += amount;
    }

    void withdraw(float amount) {
        if (amount <= balance) {
            balance -= amount;
            totalBalance -= amount;
        } else {
            cout << "Недостатньо коштів!\n";
        }
    }

    void addInterest() {
        float profit = balance * (percent - 1);
        balance += profit;
        totalBalance += profit;
    }

    void show() {
        cout << "Баланс: " << balance << " грн\n";
    }

    static void showTotal() {
        cout << "Загальний баланс: " << totalBalance << " грн\n";

    }

    static void setPercent(float perc) {
        percent = perc;
    }
};


float BankAccount::totalBalance = 0;
float BankAccount::percent = 1.10;

int main() {

    float newPercent;
    cout<<"Введіть відсоток: (0 - якщо не змінювати процент)";
    cin >> newPercent;
    if (newPercent == 0) {

    }
    else {
        BankAccount::setPercent(newPercent);
    }

    BankAccount* acc1 = new BankAccount(1000);
    BankAccount* acc2 = new BankAccount(500);

    cout<<"Початкові дані аккаунтів"<<endl;
    acc1->show();
    acc2->show();

    cout<<endl;

    cout<<"Дані після нараховування процентів"<<endl;
    acc1->addInterest();
    acc1->show();
    acc2->addInterest();
    acc2->show();

    cout<<endl;

    cout<<"Дані після поповнення балансу"<<endl;
    acc1->deposit(200);
    acc1->show();
    acc2->deposit(300);
    acc2->show();

    cout<<endl;

    cout<<"Дані після зняття грошей з балансу"<<endl;
    acc1->withdraw(300);
    acc1->show();
    acc2->withdraw(100);
    acc2->show();

    cout<<endl;

    cout << "Інформація про рахунки:"<<endl;
    acc1->show();
    acc2->show();

    cout<<endl;

    BankAccount::showTotal();

    delete acc1;
    delete acc2;

    cout << "\nПісля видалення рахунків:\n";
    BankAccount::showTotal();

    return 0;
}