// Pronar: Hadi Kicaj
#include "Ticket.h"

long long calculatePrice(TicketType /*type*/) {
    // TODO(Hadi): p.sh. I rritur 100%, Femije 50%, Student 70%, Pensionist 60%
    // i BASE_PRICE_CENTS.
    return BASE_PRICE_CENTS;
}

std::string ticketTypeName(TicketType type) {
    switch (type) {
        case TicketType::Adult:   return "I rritur";
        case TicketType::Child:   return "Femije";
        case TicketType::Student: return "Student";
        case TicketType::Senior:  return "Pensionist";
    }
    return "I panjohur";
}

void printReceipt(const Ticket& /*ticket*/, const Movie& /*movie*/, const Showtime& /*showtime*/) {
    // TODO(Hadi): shtyp nje fature te bukur: filmi, data, ora, salla, ulesja,
    // lloji i biletes, cmimi.
}
