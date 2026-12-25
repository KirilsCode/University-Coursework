#ifndef FLYLIST_H
#define FLYLIST_H

#include <string>
using std::string;

class FlyList {
private:
    static int count;
    string surname;
    string name;
    string date;
    string takeoff;
    string landing;
    bool certificate;
    string certNum;
    int idAC;
    int idIns;

public:
    static int getCount();
    bool hasCertificate() const { return certificate; }
    string getCertNum() const { return certNum; }
    string getDate() const { return date; }
    string getTakeoff() const { return takeoff; }
    string getLanding() const { return landing; }
    int getAircraftId() const { return idAC; }
    int getInstructorId() const { return idIns; }

    FlyList(const string& surname, const string& name, bool certificate, const string& certNum,
            const string& date, const string& takeoff, const string& landing,
            int idAC, int idIns);

    string toString() const;

    // === ДОБАВЛЯЕМ ЭТО ДЛЯ main.cpp ===
    string getSurname() const { return surname; }
    string getName() const { return name; }
};

#endif