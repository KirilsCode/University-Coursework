#include "FlyList.h"
#include <stdexcept>

int FlyList::count = 0;

FlyList::FlyList(const string& surname, const string& name, bool certificate, const string& certNum,
                 const string& date, const string& takeoff, const string& landing,
                 int idAC, int idIns)
        : surname(surname), name(name), date(date),
          takeoff(takeoff), landing(landing),
          certificate(certificate), certNum(certNum),
          idAC(idAC), idIns(idIns)
{
    if (surname.empty() || name.empty())
        throw std::invalid_argument("ПІБ пілота не може бути порожнім");

    if (date.empty())
        throw std::invalid_argument("Дата польоту не може бути порожньою");

    if (takeoff.empty() || landing.empty())
        throw std::invalid_argument("Час зльоту та посадки не можуть бути порожніми");

    if (certificate && certNum.empty())
        throw std::invalid_argument("Номер сертифіката не може бути порожнім, якщо сертифікат є");

    count++;
}

int FlyList::getCount() { return count; }

string FlyList::toString() const {
    return surname + " " + name +
           " | Дата: " + date +
           " | Зліт: " + takeoff +
           " | Посадка: " + landing +
           " | Сертифікат: " + (certificate ? "є (" + certNum + ")" : "немає") +
           " | Літак ID: " + std::to_string(idAC) +
           " | Інструктор ID: " + std::to_string(idIns);
}