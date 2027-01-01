#include "services/LeagueSystem.h"
#include "ui/ConsoleMenu.h"

int main() {
    LeagueSystem system;
    ConsoleMenu menu(&system);
    menu.run();
    return 0;
}
