#include "Instructors.h"
#include <stdexcept>

int Instructors::count = 0;

Instructors::Instructors(int id, const string& surname, const string& name, const string& certificate)
        : id(id), surname(surname), name(name), certificate(certificate)
{
    if (id < 0)
        throw std::invalid_argument("ID інструктора не може бути від’ємним");

    if (surname.empty() || name.empty())
        throw std::invalid_argument("Прізвище та ім'я інструктора не можуть бути порожніми");

    if (certificate.empty())
        throw std::invalid_argument("Сертифікат інструктора не може бути порожнім");

    count++;
}

int Instructors::getId() const { return id; }
string Instructors::getSurname() const { return surname; }
string Instructors::getName() const { return name; }
string Instructors::getCertificate() const { return certificate; }

int Instructors::getCount() { return count; }

string Instructors::toString() const {
    return "Інструктор #" + std::to_string(id) +
           " | " + surname + " " + name +
           " | Сертифікат: " + certificate;
}