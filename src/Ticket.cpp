// Pronar: Hadi Kicaj
#include "Ticket.h"
#include <iomanip>
#include <iostream>
#include "SeatMap.h"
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

void printReceipt(const Ticket& ticket, const Movie& movie, const Showtime& showtime) {
    std::cout << "======================================\n";
    std::cout << "           FATURA - BILETA\n";
    std::cout << "======================================\n";
    std::cout << "Bileta nr: " << ticket.id << "\n";
    std::cout << "Klienti:  " << ticket.customerName << "\n";
    std::cout << "Filmi:    " << movie.title << "\n";
    std::cout << "Data:     " << showtime.date << "\n";
    std::cout << "Ora:      " << showtime.time << "\n";
    std::cout << "Salla:    " << showtime.hall << "\n";
    std::cout << "Vendi:    " << SeatMap::seatLabel(ticket.row, ticket.col) << "\n";
    std::cout << "Lloji:    " << ticketTypeName(ticket.type) << "\n";
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Cmimi:    " << (ticket.priceCents / 100.0) << " EUR\n";
    std::cout << "======================================\n";
}
