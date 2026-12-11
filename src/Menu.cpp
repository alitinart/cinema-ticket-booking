// Pronar: Pashtrik Gegaj
#include "Menu.h"
#include "Cinema.h"
#include "Utils.h"

#include <iostream>

Menu::Menu(Cinema& cinema) : cinema(cinema) {}

void Menu::run() {
    std::cout << "=====================================\n";
    std::cout << "     KINEMA - Rezervimi i Biletave   \n";
    std::cout << "=====================================\n";
    std::cout << "(Projekti eshte ne zhvillim.)\n";

    // TODO(Pashtrik): cikli i menyse kryesore:
    //   1. Klient
    //   2. Administrator
    //   0. Dil
}

void Menu::customerMenu() {
    // TODO(Pashtrik):
    //   1. Shiko filmat dhe shfaqjet
    //   2. Rezervo bilete  (zgjidh shfaqjen -> cinema.seatsFor(id)->display()
    //                       -> zgjidh ulesen -> lloji i biletes -> printReceipt)
    //   3. Anulo bilete
    //   0. Kthehu
}

void Menu::adminMenu() {
    // TODO(Pashtrik):
    //   1. Shto film          2. Fshi film
    //   3. Shto shfaqje       4. Raporti i te ardhurave
    //   0. Kthehu
}
