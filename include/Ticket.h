#pragma once
// Pronar: Hadi Kicaj (feature/biletat)
// Biletat, llogaritja e cmimeve dhe fatura.

#include <string>
#include "Movie.h"

enum class TicketType { Adult, Child, Student, Senior };   // I rritur, Femije, Student, Pensionist

struct Ticket {
    int id = 0;
    int showtimeId = 0;
    int row = 0;
    int col = 0;
    TicketType type = TicketType::Adult;
    long long priceCents = 0;   // cmimi ne cent (p.sh. 550 = 5.50 EUR), jo double
    std::string customerName;   // emri i klientit
};

// Cmimi baze i nje bilete ne cent.
constexpr long long BASE_PRICE_CENTS = 600;

// Llogarit cmimin sipas llojit te biletes (zbritjet per femije, studente, pensioniste).
long long calculatePrice(TicketType type);

// "I rritur", "Femije", "Student", "Pensionist"
std::string ticketTypeName(TicketType type);

// Shtyp faturen e biletes ne terminal.
void printReceipt(const Ticket& ticket, const Movie& movie, const Showtime& showtime);
