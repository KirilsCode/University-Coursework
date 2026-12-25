#ifndef MENU_H
#define MENU_H

#include "aircraft_system.h"

void openMainMenu(AviationSystem &system);
void runAdminMenu(AviationSystem &system);
void runUserAuthMenu(AviationSystem &system);
void runUserSession(AviationSystem &system, User* user);

#endif