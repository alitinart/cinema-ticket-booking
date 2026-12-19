// Pronar: Hadi Kicaj
#include "Ticket.h"
long long calculatePrice(TicketType type) {
    switch (type) {
        case TicketType::Adult:   return BASE_PRICE_CENTS;
        case TicketType::Child:   return BASE_PRICE_CENTS * 50 / 100;
        case TicketType::Student: return BASE_PRICE_CENTS * 70 / 100;
        case TicketType::Senior:  return BASE_PRICE_CENTS * 60 / 100;
    }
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
