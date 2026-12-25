#ifndef HELICOPTER_H
#define HELICOPTER_H

#include "Aircraft.h"
#include <string>

class Helicopter : public Aircraft {
private:
    int rotorCount;      // кількість лопатей
    bool hasAutopilot;   // наявність автопілота

public:
    Helicopter(int id, const std::string& model, const std::string& serialNum,
               int rotorCount, bool hasAutopilot);

    std::string toString() const override;
};

#endif