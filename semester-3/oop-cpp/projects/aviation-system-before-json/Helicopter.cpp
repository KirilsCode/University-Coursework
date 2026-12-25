#include "Helicopter.h"
#include <stdexcept>

Helicopter::Helicopter(int id, const std::string& model, const std::string& serialNum,
                       int rotorCount, bool hasAutopilot)
    : Aircraft(id, model, serialNum), rotorCount(rotorCount), hasAutopilot(hasAutopilot)
{
    if (rotorCount <= 0)
        throw std::invalid_argument("Кількість лопатей вертольота повинна бути більшою за 0");
}

std::string Helicopter::toString() const {
    return "Вертоліт #" + std::to_string(getId()) +
           " | Модель: " + getModel() +
           " | Серійний номер: " + getSerialNum() +
           " | Лопатей: " + std::to_string(rotorCount) +
           " | Автопілот: " + (hasAutopilot ? "є" : "немає");
}