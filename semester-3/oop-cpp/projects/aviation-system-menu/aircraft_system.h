#ifndef AIRCRAFT_SYSTEM_H
#define AIRCRAFT_SYSTEM_H

#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <stdexcept>

using namespace std;


class AviationException : public runtime_error {
public:
    AviationException(const string &message) : runtime_error(message) {}
};

class EntityNotFound : public AviationException {
public:
    EntityNotFound(const string &message) : AviationException(message) {}
};

class InvalidData : public AviationException {
public:
    InvalidData(const string &message) : AviationException(message) {}
};

class FileError : public AviationException {
public:
    FileError(const string &message) : AviationException(message) {}
};


class BaseEntity {
protected:
    int id;

public:
    static int totalCount;

public:
    BaseEntity(int i) : id(i) {
        totalCount++;
    }
    static int getTotalCount() {
        return totalCount;
    }

    virtual ~BaseEntity() {
        totalCount--;
    }
    virtual void show() const = 0;
    virtual string getType() const = 0;
    virtual void saveToFile(ofstream &file) const = 0;

    int getId() const {
        return id;
    }

    void setId(int newId) {
        if (newId < 0) {
            throw InvalidData("ID не може бути від'ємним!");
        }
        id = newId;
    }
};

class Person : public BaseEntity {
protected:
    string surname;
    string name;

public:
    Person(int i, string s, string n) : BaseEntity(i), surname(s), name(n) {}

    string getSurname() const {
        return surname;
    }

    string getName() const {
        return name;
    }

    string getFullName() const {
        return surname + " " + name;
    }

    void setSurname(const string &s) {
        surname = s;
    }

    void setName(const string &n) {
        name = n;
    }
};

class Aircraft : public BaseEntity {
protected:
    string model;
    string serialNum;
    float pricePerHour;

public:
    Aircraft(int i, string m, string s, float price) : BaseEntity(i), model(m), serialNum(s) {
        setPricePerHour(price);
    }

    string getModel() const {
        return model;
    }

    string getSerial() const {
        return serialNum;
    }

    float getPricePerHour() const {
        return pricePerHour;
    }

    void setModel(const string &m) {
        model = m;
    }

    void setSerial(const string &s) {
        serialNum = s;
    }

    void setPricePerHour(float p) {
        if (p < 0) {
            throw InvalidData("Ціна не може бути від'ємною!");
        }
        pricePerHour = p;
    }
};


class Helicopter : public Aircraft {
private:
    int blades;

public:
    Helicopter(int i, string m, string s, int b, float price) : Aircraft(i, m, s, price) {
        setBlades(b);
    }

    void show() const override {
        cout << "[ГЕЛІКОПТЕР] ID: " << id
             << " | Модель: " << model
             << " | Лопатей: " << blades
             << " | Ціна: " << pricePerHour << " грн/год" << endl;
    }

    string getType() const override {
        return "helicopter";
    }

    void saveToFile(ofstream &file) const override {
        file << "helicopter|" << id << "|" << model << "|" << serialNum << "|"
             << blades << "|" << pricePerHour;
    }

    int getBlades() const {
        return blades;
    }

    void setBlades(int b) {
        if (b < 0) {
            throw InvalidData("Лопаті < 0!");
        }
        blades = b;
    }
};

class Drone : public Aircraft {
private:
    int batteryLife;
    bool isMilitary;

public:
    Drone(int i, string m, string s, int b, bool mil, float price) : Aircraft(i, m, s, price), isMilitary(mil) {
        setBatteryLife(b);
    }

    void show() const override {
        cout << "[ДРОН] ID: " << id
             << " | Модель: " << model
             << " | Батарея: " << batteryLife
             << " | Військовий: ";

        if (isMilitary) {
            cout << "Так";
        } else {
            cout << "Ні";
        }

        cout << " | Ціна: " << pricePerHour << " грн/год" << endl;
    }

    string getType() const override {
        return "drone";
    }

    void saveToFile(ofstream &file) const override {
        int milValue = 0;
        if (isMilitary) {
            milValue = 1;
        }

        file << "drone|" << id << "|" << model << "|" << serialNum << "|"
             << batteryLife << "|" << milValue << "|" << pricePerHour;
    }

    int getBatteryLife() const {
        return batteryLife;
    }

    bool getIsMilitary() const {
        return isMilitary;
    }

    void setBatteryLife(int b) {
        if (b < 0) {
            throw InvalidData("Батарея < 0!");
        }
        batteryLife = b;
    }

    void setIsMilitary(bool m) {
        isMilitary = m;
    }
};

class Plane : public Aircraft {
private:
    int engines;

public:
    Plane(int i, string m, string s, int e, float price) : Aircraft(i, m, s, price) {
        setEngines(e);
    }

    void show() const override {
        cout << "[ЛІТАК] ID: " << id
             << " | Модель: " << model
             << " | Двигуни: " << engines << endl;
    }

    string getType() const override {
        return "plane";
    }

    void saveToFile(ofstream &file) const override {
        file << "plane|" << id << "|" << model << "|" << serialNum << "|"
             << engines << "|" << pricePerHour;
    }

    int getEngines() const {
        return engines;
    }

    void setEngines(int e) {
        if (e < 0) {
            throw InvalidData("Двигуни < 0!");
        }
        engines = e;
    }
};


class Instructor : public Person {
private:
    string certificate;

public:
    Instructor(int i, string s, string n, string c) : Person(i, s, n), certificate(c) {}

    void show() const override {
        cout << "[ІНСТРУКТОР] ID: " << id
             << " | " << surname << " " << name
             << " (" << certificate << ")" << endl;
    }

    string getType() const override {
        return "instructor";
    }

    void saveToFile(ofstream &file) const override {
        file << id << "|" << surname << "|" << name << "|" << certificate;
    }

    string getCertificate() const {
        return certificate;
    }

    void setCertificate(const string &c) {
        certificate = c;
    }
};

class User : public Person {
private:
    bool hasCertificate;

public:
    User(int i, string s, string n, bool cert) : Person(i, s, n), hasCertificate(cert) {}

    void show() const override {
        cout << "[КОРИСТУВАЧ] ID: " << id
             << " | " << surname << " " << name
             << " | Сертифікат: ";

        if (hasCertificate) {
            cout << "Є";
        }
        else {
            cout << "Немає";
        }
        cout << endl;
    }

    string getType() const override {
        return "user";
    }

    void saveToFile(ofstream &file) const override {
        int certValue = 0;
        if (hasCertificate) {
            certValue = 1;
        }

        file << id << "|" << surname << "|" << name << "|" << certValue;
    }

    bool getHasCertificate() const {
        return hasCertificate;
    }

    void setHasCertificate(bool cert) {
        hasCertificate = cert;
    }
};


class Flight {
private:
    int id;
    int userId;
    int aircraftId;
    int instructorId;
    string date;
    float hours;
    float totalCost;

public:
    Flight(int i, int uId, int aId, int instId, string d, float h, float cost)
        : id(i), userId(uId), aircraftId(aId), instructorId(instId), date(d), hours(h), totalCost(cost) {}

    void show() const {
        cout << "[ПОЛІТ] #" << id
             << " | UserID: " << userId
             << " | AirID: " << aircraftId
             << " | Дата: " << date
             << " | Вартість: " << totalCost << endl;
    }

    void saveToFile(ofstream &file) const {
        file << id << "|" << userId << "|" << aircraftId << "|" << instructorId << "|"
             << date << "|" << hours << "|" << totalCost;
    }

    int getId() const {
        return id;
    }

    int getUserId() const {
        return userId;
    }
};


class AviationSystem {
private:
    vector<Aircraft*> aircrafts;
    vector<Instructor*> instructors;
    vector<User*> users;
    vector<Flight*> flights;

    Aircraft* findAircraftById(int id) const {
        for (size_t i = 0; i < aircrafts.size(); ++i) {
            if (aircrafts[i]->getId() == id) {
                return aircrafts[i];
            }
        }
        return nullptr;
    }

    Instructor* findInstructorById(int id) const {
        for (size_t i = 0; i < instructors.size(); ++i) {
            if (instructors[i]->getId() == id) {
                return instructors[i];
            }
        }
        return nullptr;
    }

    User* findUserById(int id) const {
        for (size_t i = 0; i < users.size(); ++i) {
            if (users[i]->getId() == id) {
                return users[i];
            }
        }
        return nullptr;
    }

    User* findUserByName(const string& surname, const string& name) const {
        for (size_t i = 0; i < users.size(); ++i) {
            if (users[i]->getSurname() == surname && users[i]->getName() == name) {
                return users[i];
            }
        }
        return nullptr;
    }

    bool fileExists(const string &filename) const {
        ifstream file(filename);
        return file.good();
    }

    int getNextFlightId() const {
        int maxId = 0;
        for (size_t i = 0; i < flights.size(); ++i) {
            if (flights[i]->getId() > maxId) {
                maxId = flights[i]->getId();
            }
        }
        return maxId + 1;
    }

    int getNextUserId() const {
        int maxId = 0;
        for (size_t i = 0; i < users.size(); ++i) {
            if (users[i]->getId() > maxId) {
                maxId = users[i]->getId();
            }
        }
        return maxId + 1;
    }

    void clearAll() {
        for (size_t i = 0; i < aircrafts.size(); ++i) {
            delete aircrafts[i];
        }
        aircrafts.clear();

        for (size_t i = 0; i < instructors.size(); ++i) {
            delete instructors[i];
        }
        instructors.clear();

        for (size_t i = 0; i < users.size(); ++i) {
            delete users[i];
        }
        users.clear();

        for (size_t i = 0; i < flights.size(); ++i) {
            delete flights[i];
        }
        flights.clear();
    }

public:
    AviationSystem() {
        if (fileExists("aviation.txt")) {
            try {
                loadFromTxt("aviation.txt");
            } catch (...) {
                cout << "Помилка завантаження." << endl;
            }
        }
    }

    ~AviationSystem() {
        try {
            saveToTxt("aviation.txt");
        } catch (...) {
        }
        clearAll();
    }

    void addAircraft(Aircraft* a) {
        if (a == nullptr) {
            throw InvalidData("NULL апарат");
        }
        aircrafts.push_back(a);
        cout << "Додано!" << endl;
    }

    void showAllAircrafts() const {
        cout << "\n=== АПАРАТИ ===" << endl;
        for (size_t i = 0; i < aircrafts.size(); ++i) {
            aircrafts[i]->show();
        }
    }

    void removeAircraft(int id) {
        for (size_t i = 0; i < aircrafts.size(); ++i) {
            if (aircrafts[i]->getId() == id) {
                delete aircrafts[i];
                aircrafts.erase(aircrafts.begin() + i);
                cout << "Видалено!" << endl;
                return;
            }
        }
        throw EntityNotFound("Апарат не знайдено!");
    }

    void editAircraft(int id) {
        Aircraft* a = findAircraftById(id);
        if (a == nullptr) {
            throw EntityNotFound("Апарат не знайдено!");
        }

        string m, s;
        float p;

        cout << "Модель: "; cin >> m;
        cout << "Серійний: "; cin >> s;
        cout << "Ціна: "; cin >> p;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            throw InvalidData("Не число");
        }

        a->setModel(m);
        a->setSerial(s);
        a->setPricePerHour(p);
        cout << "Оновлено!" << endl;
    }

    void addInstructor(Instructor* i) {
        instructors.push_back(i);
        cout << "Інструктор доданий!" << endl;
    }

    void showAllInstructors() const {
        cout << "\n=== ІНСТРУКТОРИ ===" << endl;
        for (size_t i = 0; i < instructors.size(); ++i) {
            instructors[i]->show();
        }
    }

    void removeInstructor(int id) {
        for (size_t i = 0; i < instructors.size(); ++i) {
            if (instructors[i]->getId() == id) {
                delete instructors[i];
                instructors.erase(instructors.begin() + i);
                cout << "Інструктора видалено!" << endl;
                return;
            }
        }
        throw EntityNotFound("Інструктора не знайдено!");
    }

    User* loginUser(const string& surname, const string& name) {
        User* u = findUserByName(surname, name);
        if (u == nullptr) {
            throw EntityNotFound("Користувача не знайдено!");
        }
        return u;
    }

    void registerUser(string s, string n, bool c) {
        if (findUserByName(s, n) != nullptr) {
            throw InvalidData("Юзер вже існує");
        }
        users.push_back(new User(getNextUserId(), s, n, c));
        cout << "Користувача додано!" << endl;
    }

    void bookFlight(int uid, int aid, int iid, string d, float h) {
        if (findUserById(uid) == nullptr) {
            throw EntityNotFound("Користувача немає");
        }

        Aircraft* a = findAircraftById(aid);
        if (a == nullptr) {
            throw EntityNotFound("Апарата немає");
        }

        float cost = a->getPricePerHour() * h;
        if (iid != -1) {
            cost = cost + (500 * h);
        }

        flights.push_back(new Flight(getNextFlightId(), uid, aid, iid, d, h, cost));
        cout << "Політ створено! Вартість: " << cost << endl;
    }

    void showUserFlights(int uid) const {
        cout << "\n=== ПОЛЬОТИ ===" << endl;
        for (size_t i = 0; i < flights.size(); ++i) {
            if (flights[i]->getUserId() == uid) {
                flights[i]->show();
            }
        }
    }

    void saveToTxt(const string &filename) {
        ofstream file(filename);

        file << "AIRCRAFT\n";
        for (size_t i = 0; i < aircrafts.size(); ++i) {
            aircrafts[i]->saveToFile(file);
            file << "\n";
        }

        file << "INSTRUCTOR\n";
        for (size_t i = 0; i < instructors.size(); ++i) {
            instructors[i]->saveToFile(file);
            file << "\n";
        }

        file << "USER\n";
        for (size_t i = 0; i < users.size(); ++i) {
            users[i]->saveToFile(file);
            file << "\n";
        }

        file << "FLIGHT\n";
        for (size_t i = 0; i < flights.size(); ++i) {
            flights[i]->saveToFile(file);
            file << "\n";
        }

        file.close();
    }

    vector<string> splitString(const string &str, char delimiter) const {
        vector<string> result;
        string current;
        for (size_t i = 0; i < str.length(); ++i) {
            if (str[i] == delimiter) {
                result.push_back(current);
                current = "";
            } else {
                current = current + str[i];
            }
        }
        result.push_back(current);
        return result;
    }

    void loadFromTxt(const string &filename) {
        ifstream file(filename);
        if (!file.is_open()) {
            return;
        }

        clearAll();
        string line;
        string sect;

        while (getline(file, line)) {
            if (line.empty()) {
                continue;
            }

            if (line == "AIRCRAFT" || line == "INSTRUCTOR" || line == "USER" || line == "FLIGHT") {
                sect = line;
                continue;
            }

            try {
                vector<string> p = splitString(line, '|');
                if (sect == "AIRCRAFT") {
                    if (p.size() >= 6) {
                        int id = stoi(p[1]);
                        string type = p[0];
                        string model = p[2];
                        string serial = p[3];
                        float price = stof(p[p.size() - 1]);

                        if (type == "helicopter") {
                            int blades = stoi(p[4]);
                            aircrafts.push_back(new Helicopter(id, model, serial, blades, price));
                        }
                        else if (type == "drone") {
                            int battery = stoi(p[4]);
                            int milVal = stoi(p[5]);
                            bool isMil = false;
                            if (milVal == 1) {
                                isMil = true;
                            }
                            aircrafts.push_back(new Drone(id, model, serial, battery, isMil, price));
                        }
                        else if (type == "plane") {
                            int engines = stoi(p[4]);
                            aircrafts.push_back(new Plane(id, model, serial, engines, price));
                        }
                    }
                }
                else if (sect == "INSTRUCTOR") {
                    int id = stoi(p[0]);
                    instructors.push_back(new Instructor(id, p[1], p[2], p[3]));
                }
                else if (sect == "USER") {
                    int id = stoi(p[0]);
                    int certVal = stoi(p[3]);
                    bool hasCert = false;
                    if (certVal == 1) {
                        hasCert = true;
                    }
                    users.push_back(new User(id, p[1], p[2], hasCert));
                }
                else if (sect == "FLIGHT") {
                    int id = stoi(p[0]);
                    int uid = stoi(p[1]);
                    int aid = stoi(p[2]);
                    int iid = stoi(p[3]);
                    string date = p[4];
                    float hours = stof(p[5]);
                    float cost = stof(p[6]);
                    flights.push_back(new Flight(id, uid, aid, iid, date, hours, cost));
                }
            } catch (...) {
                continue;
            }
        }
        file.close();
    }
};

#endif