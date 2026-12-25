#include "json_utils.h"
#include <fstream>

// ======================== SAVE ==========================
void saveAllToJSON(
    const std::vector<Aircraft>& aircrafts,
    const std::vector<Helicopter>& helicopters,
    const std::vector<Drone>& drones,
    const std::vector<Instructors>& instructors,
    const std::vector<FlyList>& flights,
    const std::string& filename
) {
    json j;

    for (auto& a : aircrafts) {
        j["aircrafts"].push_back({
            {"id", a.getId()},
            {"model", a.getModel()},
            {"serial", a.getSerialNum()}
        });
    }

    for (auto& h : helicopters) {
        j["helicopters"].push_back({
            {"id", h.getId()},
            {"model", h.getModel()},
            {"serial", h.getSerialNum()},
            {"rotors", h.getRotorCount()},
            {"autopilot", h.getAutopilot()}
        });
    }

    for (auto& d : drones) {
        j["drones"].push_back({
            {"id", d.getId()},
            {"model", d.getModel()},
            {"serial", d.getSerialNum()},
            {"battery", d.getBatteryLife()},
            {"military", d.getMilitary()}
        });
    }

    for (auto& i : instructors) {
        j["instructors"].push_back({
            {"id", i.getId()},
            {"surname", i.getSurname()},
            {"name", i.getName()},
            {"cert", i.getCertificate()}
        });
    }

    for (auto& f : flights) {
        j["flights"].push_back({
            {"surname", f.getSurname()},
            {"name", f.getName()},
            {"certificate", f.hasCertificate()},
            {"certNum", f.getCertNum()},
            {"date", f.getDate()},
            {"takeoff", f.getTakeoff()},
            {"landing", f.getLanding()},
            {"idAC", f.getAircraftId()},
            {"idIns", f.getInstructorId()}
        });
    }

    std::ofstream file(filename);
    file << j.dump(4);
}


// ======================== LOAD ==========================
void loadAllFromJSON(
    std::vector<Aircraft>& aircrafts,
    std::vector<Helicopter>& helicopters,
    std::vector<Drone>& drones,
    std::vector<Instructors>& instructors,
    std::vector<FlyList>& flights,
    const std::string& filename
) {
    std::ifstream file(filename);
    if (!file.is_open()) return;

    json j;
    file >> j;

    for (auto& a : j["aircrafts"]) {
        aircrafts.emplace_back(
            a["id"], a["model"], a["serial"]
        );
    }

    for (auto& h : j["helicopters"]) {
        helicopters.emplace_back(
            h["id"], h["model"], h["serial"], h["rotors"], h["autopilot"]
        );
    }

    for (auto& d : j["drones"]) {
        drones.emplace_back(
            d["id"], d["model"], d["serial"], d["battery"], d["military"]
        );
    }

    for (auto& i : j["instructors"]) {
        instructors.emplace_back(
            i["id"], i["surname"], i["name"], i["cert"]
        );
    }

    for (auto& f : j["flights"]) {
        flights.emplace_back(
            f["surname"], f["name"], f["certificate"], f["certNum"],
            f["date"], f["takeoff"], f["landing"], f["idAC"], f["idIns"]
        );
    }
}