// Pika hyrese e programit.
// Ngarkon te dhenat, hap menyne kryesore dhe ruan te dhenat ne dalje.

#include "Cinema.h"
#include "FileManager.h"
#include "Menu.h"

int main() {
    const std::string dataDir = "data";

    Cinema cinema;
    FileManager::load(cinema, dataDir);

    Menu menu(cinema);
    menu.run();

    FileManager::save(cinema, dataDir);
    return 0;
}
