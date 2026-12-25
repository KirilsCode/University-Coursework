#ifndef INSTRUCTORS_H
#define INSTRUCTORS_H

#include <string>
#include "BaseEntity.h"
using std::string;

class Instructors : public BaseEntity {
private:
    static int count;
    int id;
    string surname;
    string name;
    string certificate;

public:
    Instructors(int id, const string& surname, const string& name, const string& certificate);

    int getId() const;
    string getSurname() const;
    string getName() const;
    string getCertificate() const;

    static int getCount();
    string toString() const override;
};

#endif