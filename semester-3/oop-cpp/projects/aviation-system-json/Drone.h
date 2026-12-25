#ifndef DRONE_H
#define DRONE_H

#include "Aircraft.h"
#include <string>

class Drone : public Aircraft {
private:
    int batteryLife;     // час роботи батареї у хвилинах
    bool isMilitary;     // військовий або цивільний дрон

public:
    int getBatteryLife() const { return batteryLife; }
    bool getMilitary() const { return isMilitary; }

    Drone(int id, const std::string& model, const std::string& serialNum,
          int batteryLife, bool isMilitary);

    std::string toString() const override;
};

#endif