#ifndef AIRCRAFT_H
#define AIRCRAFT_H

#include <string>
#include "BaseEntity.h"
using std::string;

class Aircraft : public BaseEntity {
private:
    static int count;
    int id;
    string model;
    string serialNum;

public:
    Aircraft(int id, const string& model, const string& serialNum);

    int getId() const;
    string getModel() const;
    string getSerialNum() const;

    static int getCount();
    string toString() const override;
};

#endif