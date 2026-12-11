// Pronar: Nart Aliti
#include "SeatMap.h"

SeatMap::SeatMap() = default;

bool SeatMap::isAvailable(int /*row*/, int /*col*/) const {
    // TODO(Nart): kontrollo kufijte dhe ktheje !taken[row][col].
    return false;
}

bool SeatMap::book(int /*row*/, int /*col*/) {
    // TODO(Nart)
    return false;
}

bool SeatMap::release(int /*row*/, int /*col*/) {
    // TODO(Nart)
    return false;
}

int SeatMap::availableCount() const {
    // TODO(Nart)
    return 0;
}

void SeatMap::display() const {
    // TODO(Nart): vizato "EKRANI" lart dhe cdo rresht si:
    //   A  [ ] [ ] [X] [ ] ...
    // me numrat e kolonave poshte.
}

bool SeatMap::parseSeat(const std::string& /*code*/, int& /*row*/, int& /*col*/) {
    // TODO(Nart): "c7" ose "C7" -> row=2, col=6. Refuzo "Z99", "", "7C".
    return false;
}

std::string SeatMap::seatLabel(int /*row*/, int /*col*/) {
    // TODO(Nart)
    return "";
}
