#ifndef FLYLIST_H
#define FLYLIST_H

#include <string>
#include "BaseEntity.h"
using std::string;

class FlyList : public BaseEntity {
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
    FlyList(const string& surname, const string& name, bool certificate, const string& certNum,
            const string& date, const string& takeoff, const string& landing,
            int idAC, int idIns);

    static int getCount();
    string toString() const override;
};

#endif