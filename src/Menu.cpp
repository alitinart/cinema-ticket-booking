
// Pronar: Pashtrik Gegaj
#include "Menu.h"
#include "Cinema.h"
#include "Utils.h"

#include <iostream>
#include <limits>
#include <vector>

// Shfaq filmat dhe oraret
void showMovies(Cinema& cinema) {
    const auto& movies = cinema.getMovies();

    if (movies.empty()) {
        printError("Nuk ka filma ne dispozicion.");
        return;
    }

    std::cout << "\n========== FILMAT ==========\n";

    for (const auto& movie : movies) {
        std::cout << "\nID: " << movie.id
                  << " | " << movie.title
                  << " | " << movie.genre
                  << " | " << movie.durationMinutes << " min"
                  << " | " << movie.ageRating << '\n';

        const auto shows = cinema.getShowtimesForMovie(movie.id);

        for (const auto& show : shows) {
            std::cout << "  Shfaqja ID: " << show.id
                      << " | Data: " << show.date
                      << " | Ora: " << show.time
                      << " | Salla: " << show.hall << '\n';
        }
    }
}

// Zgjedh llojin e biletes
TicketType askTicketType() {
    std::cout << "\nLloji i biletes:\n"
              << "1. I rritur\n"
              << "2. Femije\n"
              << "3. Student\n"
              << "4. Pensionist\n";

    const int choice = readInt("Zgjedhja: ", 1, 4);

    switch (choice) {
        case 2: return TicketType::Child;
        case 3: return TicketType::Student;
        case 4: return TicketType::Senior;
        default: return TicketType::Adult;
    }
}

// Rezervimi i biletes
void bookScreen(Cinema& cinema) {
    showMovies(cinema);

    const int showId = readInt(
        "\nID e shfaqjes per rezervim: ", 1,
        std::numeric_limits<int>::max()
    );

    const Showtime* show = cinema.findShowtime(showId);

    if (!show) {
        printError("Shfaqja nuk u gjet.");
        return;
    }

    SeatMap* seats = cinema.seatsFor(showId);

    if (!seats || seats->availableCount() == 0) {
        printError("Nuk ka ulese te lira.");
        return;
    }

    seats->display();

    const std::string seatCode = readLine("Zgjedh ulesen (p.sh. C7): ");

    int row, col;

    if (!SeatMap::parseSeat(seatCode, row, col) ||
        !seats->isAvailable(row, col)) {
        printError("Ulesja nuk eshte valide ose eshte e zene.");
        return;
    }

    const std::string customerName = readLine("Emri dhe mbiemri: ");
    const TicketType type = askTicketType();

    const int ticketId = cinema.bookSeat(
        showId, seatCode, type, customerName
    );

    if (ticketId == -1) {
        printError("Rezervimi deshtoi.");
        return;
    }

    const Ticket* ticket = cinema.findTicket(ticketId);
    const Movie* movie = cinema.findMovie(show->movieId);

    if (ticket && movie) {
        printSuccess("Rezervimi u krye me sukses!");
        printReceipt(*ticket, *movie, *show);
    }
}

// Anulimi i biletes
void cancelScreen(Cinema& cinema) {
    const int ticketId = readInt(
        "\nShkruaj ID e biletes: ", 1,
        std::numeric_limits<int>::max()
    );

    const Ticket* ticket = cinema.findTicket(ticketId);

    if (!ticket) {
        printError("Bileta nuk u gjet.");
        return;
    }

    std::cout << "\nBileta ID: " << ticket->id
              << "\nKlienti: " << ticket->customerName
              << "\nCmimi: " << formatMoney(ticket->priceCents)
              << "\n";

    const int confirm = readInt(
        "A deshiron ta anulosh? (1=Po, 0=Jo): ", 0, 1
    );

    if (confirm == 0) {
        std::cout << "Anulimi u ndal.\n";
        return;
    }

    if (cinema.cancelTicket(ticketId)) {
        printSuccess("Bileta u anulua me sukses!");
    } else {
        printError("Anulimi deshtoi.");
    }
}

Menu::Menu(Cinema& cinema) : cinema(cinema) {}

void Menu::run() {
    while (true) {
        std::cout << "\n=====================================\n"
                  << "     KINEMA - Rezervimi i Biletave\n"
                  << "=====================================\n"
                  << "1. Klient\n"
                  << "2. Administrator\n"
                  << "0. Dil\n";

        const int choice = readInt("Zgjedhja: ", 0, 2);

        if (choice == 0) {
            std::cout << "Mirupafshim!\n";
            return;
        }

        if (choice == 1) {
            customerMenu();
        } else {
            adminMenu();
        }
    }
}

void Menu::customerMenu() {
    while (true) {
        std::cout << "\n========== MENYJA E KLIENTIT ==========\n"
                  << "1. Shiko filmat dhe shfaqjet\n"
                  << "2. Kerko film\n"
                  << "3. Rezervo bilete\n"
                  << "4. Anulo bilete\n"
                  << "0. Kthehu\n";

        const int choice = readInt("Zgjedhja: ", 0, 4);

        if (choice == 0) {
            return;
        }

        switch (choice) {
            case 1:
                showMovies(cinema);
                break;

            case 2: {
                const std::string query = readLine("Kerko filmin: ");
                const auto results = cinema.searchMovies(query);

                if (results.empty()) {
                    printError("Nuk u gjet asnje film.");
                } else {
                    for (const auto& movie : results) {
                        std::cout << "ID: " << movie.id
                                  << " | " << movie.title
                                  << " | " << movie.genre << '\n';
                    }
                }
                break;
            }

            case 3:
                bookScreen(cinema);
                break;

            case 4:
                cancelScreen(cinema);
                break;
        }
    }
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
