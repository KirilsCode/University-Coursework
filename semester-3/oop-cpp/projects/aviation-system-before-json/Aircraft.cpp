#include "Aircraft.h"
#include <stdexcept>

int Aircraft::count = 0;

Aircraft::Aircraft(int id, const string& model, const string& serialNum)
        : id(id), model(model), serialNum(serialNum)
{
    if (id < 0)
        throw std::invalid_argument("ID не може бути від’ємним");

    if (model.empty())
        throw std::invalid_argument("Модель не може бути порожньою");

    count++;
}

int Aircraft::getId() const { return id; }
string Aircraft::getModel() const { return model; }
string Aircraft::getSerialNum() const { return serialNum; }
int Aircraft::getCount() { return count; }

string Aircraft::toString() const {
    return "Літак #" + std::to_string(id) +
           " | Модель: " + model +
           " | Серійний номер: " + serialNum;
}