#ifndef JSON_UTILS_H
#define JSON_UTILS_H

#include <vector>
#include <string>
#include "json.hpp"
using json = nlohmann::json;

#include "Aircraft.h"
#include "Helicopter.h"
#include "Drone.h"
#include "Instructors.h"
#include "FlyList.h"

void saveAllToJSON(
    const std::vector<Aircraft>& aircrafts,
    const std::vector<Helicopter>& helicopters,
    const std::vector<Drone>& drones,
    const std::vector<Instructors>& instructors,
    const std::vector<FlyList>& flights,
    const std::string& filename
);

void loadAllFromJSON(
    std::vector<Aircraft>& aircrafts,
    std::vector<Helicopter>& helicopters,
    std::vector<Drone>& drones,
    std::vector<Instructors>& instructors,
    std::vector<FlyList>& flights,
    const std::string& filename
);

#endif