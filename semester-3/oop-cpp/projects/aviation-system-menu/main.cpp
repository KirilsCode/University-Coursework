#include "aircraft_system.h"
#include "menu.h"



int main() {
    try {
        AviationSystem system;
        openMainMenu(system);
    }
    catch (const exception &e) {
        cerr << "Критична помилка: " << e.what() << endl;
        return 1;
    }
    return 0;
}