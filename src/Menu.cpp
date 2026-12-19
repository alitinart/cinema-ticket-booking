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
    bool running = true;
    while (running) {
        int choice = readInt(
            "\n1. Shto film\n2. Fshi film\n3. Shto shfaqje\n4. Raporti i te ardhurave\n0. Kthehu\nZgjedhja juaj: ",
            0, 4);

        switch (choice) {
            case 1: {
                std::string title = readLine("Titulli i filmit: ");
                std::string genre = readLine("Zhanri: ");
                int duration = readInt("Kohezgjatja (minuta): ", 1, 600);
                std::string ageRating = readLine("Kufiri i moshes (p.sh. 12+): ");
                int id = cinema.addMovie(title, genre, duration, ageRating);
                printSuccess("Filmi u shtua me ID: " + std::to_string(id));
                break;
            }
            case 2: {
                int movieId = readInt("ID e filmit per fshirje: ", 1, 1000000);
                bool ok = cinema.removeMovie(movieId);
                if (ok) {
                    printSuccess("Filmi u fshi.");
                } else {
                    printError("Filmi nuk u fshi. Nuk ekziston ose ka bileta te shitura.");
                }
                break;
            }
            case 3: {
                int movieId = readInt("ID e filmit per shfaqje te re: ", 1, 1000000);
                std::string date = readLine("Data (YYYY-MM-DD): ");
                std::string time = readLine("Ora (HH:MM): ");
                int hall = readInt("Numri i salles: ", 1, 100);
                int id = cinema.addShowtime(movieId, date, time, hall);
                if (id == -1) {
                    printError("Ky film nuk ekziston.");
                } else {
                    printSuccess("Shfaqja u shtua me ID: " + std::to_string(id));
                }
                break;
            }
            case 4: {
                long long total = cinema.totalRevenueCents();
                std::cout << "Te ardhurat gjithsej: " << formatMoney(total) << "\n";

                int movieId = readInt("Shkruaj ID e filmit per raport specifik (0 per anashkalim): ", 0, 1000000);
                if (movieId != 0) {
                    long long movieRevenue = cinema.revenueForMovieCents(movieId);
                    std::cout << "Te ardhurat per kete film: " << formatMoney(movieRevenue) << "\n";
                }
                break;
            }
            case 0:
                running = false;
                break;
        }
    }
}
