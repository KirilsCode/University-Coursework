#include "menu.h"
#include <iostream>

using namespace std;

int BaseEntity::totalCount = 0;

void openMainMenu(AviationSystem &sys) {
    while (true) {
        cout << "\n=== АВІАЦІЙНА СИСТЕМА ===" << endl;
        cout << "1. Вхід як АДМІНІСТРАТОР" << endl;
        cout << "2. Вхід як КОРИСТУВАЧ" << endl;
        cout << "0. Вихід та Збереження" << endl;
        cout << "Ваш вибір: ";

        int choice;
        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            continue;
        }

        switch (choice) {
            case 1:
                runAdminMenu(sys);
                break;
            case 2:
                runUserAuthMenu(sys);
                break;
            case 0:
                cout << "Дані збережено. До побачення!" << endl;
                return;
            default:
                cout << "Невірний вибір." << endl;
        }
    }
}

void runAdminMenu(AviationSystem &sys) {
    while (true) {
        cout << "\n--- ПАНЕЛЬ АДМІНІСТРАТОРА ---" << endl;
        cout << "1. Показати всі апарати" << endl;
        cout << "2. Додати апарат" << endl;
        cout << "3. Редагувати апарат" << endl;
        cout << "4. Видалити апарат" << endl;
        cout << "--------------------" << endl;
        cout << "5. Показати інструкторів" << endl;
        cout << "6. Додати інструктора" << endl;
        cout << "7. Видалити інструктора" << endl;
        cout << "--------------------" << endl;
        cout << "8. Зберегти зміни у файл" << endl;
        cout << "9. Показати загальну кількість сутностей" << endl;
        cout << "0. Назад" << endl;
        cout << "Вибір: ";

        int ch; cin >> ch;
        if (cin.fail()) {
            cin.clear(); cin.ignore(1000, '\n'); continue;
        }

        try {
            switch (ch) {
                case 1: sys.showAllAircrafts(); break;
                case 2: {
                    cout << "\nТип (1-Гелікоптер, 2-Дрон, 3-Літак): ";
                    int t; cin >> t;
                    int id; cout << "ID: "; cin >> id;
                    string m, s;
                    cout << "Модель: "; cin >> m;
                    cout << "Серійний номер: "; cin >> s;
                    float pr; cout << "Ціна за годину: "; cin >> pr;

                    if (t == 1) {
                        int b; cout << "Кількість лопатей: "; cin >> b;
                        sys.addAircraft(new Helicopter(id, m, s, b, pr));
                    } else if (t == 2) {
                        int b, mil;
                        cout << "Батарея (хв): "; cin >> b;
                        cout << "Військовий (1-Так, 0-Ні): "; cin >> mil;
                        sys.addAircraft(new Drone(id, m, s, b, (mil == 1), pr));
                    } else if (t == 3) {
                        int e; cout << "Кількість двигунів: "; cin >> e;
                        sys.addAircraft(new Plane(id, m, s, e, pr));
                    }
                    break;
                }
                case 3: {
                    int id; cout << "Введіть ID для редагування: "; cin >> id;
                    sys.editAircraft(id);
                    break;
                }
                case 4: {
                    int id; cout << "Введіть ID для видалення: "; cin >> id;
                    sys.removeAircraft(id);
                    break;
                }
                case 5: sys.showAllInstructors(); break;
                case 6: {
                    int id; string sn, n, c;
                    cout << "ID: "; cin >> id;
                    cout << "Прізвище: "; cin >> sn;
                    cout << "Ім'я: "; cin >> n;
                    cout << "Сертифікат: "; cin >> c;
                    sys.addInstructor(new Instructor(id, sn, n, c));
                    break;
                }
                case 7: {
                    int id; cout << "Введіть ID інструктора: "; cin >> id;
                    sys.removeInstructor(id);
                    break;
                }
                case 8:
                    sys.saveToTxt("aviation.txt");
                    cout << "Успішно збережено!" << endl;
                    break;
                case 9:
                    cout << "Загальна кількість сутностей: " << BaseEntity::totalCount << endl;
                    break;
                case 0: return;
                default: cout << "Невірний вибір." << endl;
            }
        } catch (const exception &e) {
            cout << "ПОМИЛКА: " << e.what() << endl;
        }
    }
}

void runUserAuthMenu(AviationSystem &sys) {
    while (true) {
        cout << "\n--- ВХІД КОРИСТУВАЧА ---" << endl;
        cout << "1. Увійти (Логін)" << endl;
        cout << "2. Реєстрація нового користувача" << endl;
        cout << "0. Назад" << endl;
        cout << "Вибір: ";

        int ch; cin >> ch;
        if (cin.fail()) { cin.clear(); cin.ignore(1000, '\n'); continue; }

        try {
            if (ch == 1) {
                string s, n;
                cout << "Прізвище: "; cin >> s;
                cout << "Ім'я: "; cin >> n;
                User* u = sys.loginUser(s, n);
                cout << "Вітаємо, " << u->getName() << "!" << endl;
                runUserSession(sys, u);
            }
            else if (ch == 2) {
                string s, n;
                int c;
                cout << "Прізвище: "; cin >> s;
                cout << "Ім'я: "; cin >> n;
                cout << "Маєте сертифікат пілота? (1-Так, 0-Ні): "; cin >> c;
                sys.registerUser(s, n, (c == 1));
            }
            else if (ch == 0) return;
        } catch (const exception &e) {
            cout << "ПОМИЛКА: " << e.what() << endl;
        }
    }
}

void runUserSession(AviationSystem &sys, User* user) {
    while (true) {
        cout << "\n--- КАБІНЕТ: " << user->getFullName() << " ---" << endl;
        cout << "1. Забронювати політ" << endl;
        cout << "2. Мої польоти" << endl;
        cout << "3. Переглянути доступні апарати" << endl;
        cout << "4. Переглянути інструкторів" << endl;
        cout << "0. Вийти з аккаунту" << endl;
        cout << "Вибір: ";

        int ch; cin >> ch;
        if (cin.fail()) { cin.clear(); cin.ignore(1000, '\n'); continue; }

        try {
            switch (ch) {
                case 1: {
                    int aid, iid;
                    string date;
                    float hours;

                    cout << "\nВведіть ID апарату: "; cin >> aid;
                    cout << "Введіть ID інструктора (-1 якщо без): "; cin >> iid;
                    cout << "Дата (напр. 24.11.2025): "; cin >> date;
                    cout << "Кількість годин: "; cin >> hours;

                    sys.bookFlight(user->getId(), aid, iid, date, hours);
                    break;
                }
                case 2:
                    sys.showUserFlights(user->getId());
                    break;
                case 3:
                    sys.showAllAircrafts();
                    break;
                case 4:
                    sys.showAllInstructors();
                    break;
                case 0:
                    return;
                default:
                    cout << "Невірний вибір." << endl;
            }
        } catch (const exception &e) {
            cout << "ПОМИЛКА: " << e.what() << endl;
        }
    }
}