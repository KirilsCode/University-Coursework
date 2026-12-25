#include <iostream>
#include <vector>
#include <regex>

#include "Aircraft.h"
#include "Helicopter.h"
#include "Drone.h"
#include "Instructors.h"
#include "FlyList.h"

using namespace std;

// =======================
//     МЕНЮ АДМІНІСТРАТОРА
// =======================
void menuAdmin() {
    cout << "\n=== Меню адміністратора ===\n"
         << "1 — Додати літак\n"
         << "2 — Додати вертоліт\n"
         << "3 — Додати дрон\n"
         << "4 — Додати інструктора\n"
         << "5 — Показати всі літаки\n"
         << "6 — Показати всі вертольоти\n"
         << "7 — Показати всі дрони\n"
         << "8 — Показати всі летальні апарати\n"
         << "9 — Показати всіх інструкторів\n"
         << "10 — Показати журнал польотів\n"
         << "0 — Вихід\n";
}

// =======================
//       МЕНЮ ПІЛОТА
// =======================
void menuPilot() {
    cout << "\n=== Меню пілота ===\n"
         << "1 — Додати запис польоту\n"
         << "2 — Мої польоти\n"
         << "0 — Вихід\n";
}

int main() {
    vector<Aircraft> aircrafts;
    vector<Helicopter> helicopters;
    vector<Drone> drones;
    vector<Instructors> instructors;
    vector<FlyList> flights;

    // поліморфний список ВСІХ літальних апаратів
    vector<BaseEntity*> allAviation;

    while (true) {
        cout << "\n=== Вхід до системи ===\n"
             << "1 — Адміністратор\n"
             << "2 — Пілот\n"
             << "0 — Вихід\n"
             << "Ваш вибір: ";

        int role;
        cin >> role;

        if (role == 0) {
            cout << "\nДо побачення!\n";
            break;
        }

        // =====================================================================
        //                              А Д М І Н
        // =====================================================================
        if (role == 1) {
            while (true) {
                menuAdmin();
                int choice;
                cin >> choice;

                if (choice == 0) break;

                try {
                    // ---------------------------------------------------------
                    // 1 — Додати літак
                    // ---------------------------------------------------------
                    if (choice == 1) {
                        int id;
                        string model, serial;

                        cout << "ID: "; cin >> id;
                        cout << "Модель: "; cin >> model;
                        cout << "Серійний номер: "; cin >> serial;

                        aircrafts.emplace_back(id, model, serial);
                        allAviation.push_back(new Aircraft(id, model, serial));

                        cout << "Літак додано!\n";
                    }

                    // ---------------------------------------------------------
                    // 2 — Додати вертоліт
                    // ---------------------------------------------------------
                    else if (choice == 2) {
                        int id, rotor;
                        bool autoPilot;
                        string model, serial;

                        cout << "ID: "; cin >> id;
                        cout << "Модель: "; cin >> model;
                        cout << "Серійний номер: "; cin >> serial;
                        cout << "К-сть лопатей: "; cin >> rotor;
                        cout << "Автопілот (1/0): "; cin >> autoPilot;

                        helicopters.emplace_back(id, model, serial, rotor, autoPilot);
                        allAviation.push_back(new Helicopter(id, model, serial, rotor, autoPilot));

                        cout << "Вертоліт додано!\n";
                    }

                    // ---------------------------------------------------------
                    // 3 — Додати дрон
                    // ---------------------------------------------------------
                    else if (choice == 3) {
                        int id, battery;
                        bool mil;
                        string model, serial;

                        cout << "ID: "; cin >> id;
                        cout << "Модель: "; cin >> model;
                        cout << "Серійний номер: "; cin >> serial;
                        cout << "Час роботи батареї (хв): "; cin >> battery;
                        cout << "Військовий (1/0): "; cin >> mil;

                        drones.emplace_back(id, model, serial, battery, mil);
                        allAviation.push_back(new Drone(id, model, serial, battery, mil));

                        cout << "Дрон додано!\n";
                    }

                    // ---------------------------------------------------------
                    // 4 — Додати інструктора
                    // ---------------------------------------------------------
                    else if (choice == 4) {
                        int id;
                        string surname, name, cert;

                        cout << "ID інструктора: "; cin >> id;
                        cout << "Прізвище: "; cin >> surname;
                        cout << "Ім'я: "; cin >> name;
                        cout << "Сертифікат: "; cin >> cert;

                        instructors.emplace_back(id, surname, name, cert);
                        cout << "Інструктора додано!\n";
                    }

                    // ---------------------------------------------------------
                    // 5 — Показати всі літаки
                    // ---------------------------------------------------------
                    else if (choice == 5) {
                        cout << "\n=== ЛІТАКИ ===\n";
                        for (auto &a : aircrafts)
                            cout << a.toString() << endl;
                    }

                    // ---------------------------------------------------------
                    // 6 — Показати всі вертольоти
                    // ---------------------------------------------------------
                    else if (choice == 6) {
                        cout << "\n=== ВЕРТОЛЬОТИ ===\n";
                        for (auto &h : helicopters)
                            cout << h.toString() << endl;
                    }

                    // ---------------------------------------------------------
                    // 7 — Показати всі дрони
                    // ---------------------------------------------------------
                    else if (choice == 7) {
                        cout << "\n=== ДРОНИ ===\n";
                        for (auto &d : drones)
                            cout << d.toString() << endl;
                    }

                    // ---------------------------------------------------------
                    // 8 — ВСІ ЛЕТАЛЬНІ АПАРАТИ (поліморфізм!)
                    // ---------------------------------------------------------
                    else if (choice == 8) {
                        cout << "\n=== ВСІ ЛЕТАЛЬНІ АПАРАТИ ===\n";
                        for (auto *e : allAviation)
                            cout << e->toString() << endl;
                    }

                    // ---------------------------------------------------------
                    // 9 — Список інструкторів
                    // ---------------------------------------------------------
                    else if (choice == 9) {
                        cout << "\n=== ІНСТРУКТОРИ ===\n";
                        for (auto &i : instructors)
                            cout << i.toString() << endl;
                    }

                    // ---------------------------------------------------------
                    // 10 — Журнал польотів
                    // ---------------------------------------------------------
                    else if (choice == 10) {
                        cout << "\n=== ЖУРНАЛ ПОЛЬОТІВ ===\n";
                        for (auto &f : flights)
                            cout << f.toString() << endl;
                    }

                } catch (const exception &e) {
                    cout << "Помилка: " << e.what() << endl;
                }
            }
        }

        // =====================================================================
        //                                 П І Л О Т
        // =====================================================================
        if (role == 2) {
            string pSurname, pName;
            cout << "Прізвище: "; cin >> pSurname;
            cout << "Ім'я: "; cin >> pName;

            while (true) {
                menuPilot();
                int choice;
                cin >> choice;

                if (choice == 0) break;

                try {
                    // ---------------------------------------------------------
                    // 1 — Додати запис польоту
                    // ---------------------------------------------------------
                    if (choice == 1) {
                        bool cert;
                        string certNum;
                        string date, takeoff, landing;
                        int idAC, idIns;

                        cout << "Сертифікат є? (1/0): "; cin >> cert;
                        cout << "Номер сертифіката: "; cin >> certNum;
                        cout << "Дата (ДД.ММ.РРРР): "; cin >> date;
                        cout << "Зліт (ГГ:ХХ): "; cin >> takeoff;
                        cout << "Посадка (ГГ:ХХ): "; cin >> landing;
                        cout << "ID ЛА (літак/вертоліт/дрон): "; cin >> idAC;
                        cout << "ID інструктора: "; cin >> idIns;

                        flights.emplace_back(
                            pSurname, pName,
                            cert, certNum,
                            date, takeoff, landing,
                            idAC, idIns
                        );

                        cout << "Запис додано!\n";
                    }

                    // ---------------------------------------------------------
                    // 2 — Мої польоти
                    // ---------------------------------------------------------
                    else if (choice == 2) {
                        cout << "\n=== Мої польоти ===\n";
                        for (auto &f : flights)
                            if (f.toString().find(pSurname + " " + pName) != string::npos)
                                cout << f.toString() << endl;
                    }

                } catch (const exception &e) {
                    cout << "Помилка: " << e.what() << endl;
                }
            }
        }
    }

    return 0;
}