#include "Drone.h"
#include <stdexcept>

Drone::Drone(int id, const std::string& model, const std::string& serialNum, int batteryLife, bool isMilitary)
    : Aircraft(id, model, serialNum), batteryLife(batteryLife), isMilitary(isMilitary)
{
    if (batteryLife <= 0)
        throw std::invalid_argument("Час роботи батареї повинен бути більшим за 0");
}

std::string Drone::toString() const {
    return "Дрон #" + std::to_string(getId()) +
           " | Модель: " + getModel() +
           " | Серійний номер: " + getSerialNum() +
           " | Робота батареї: " + std::to_string(batteryLife) + " хв" +
           " | Тип: " + (isMilitary ? "військовий" : "цивільний");
}