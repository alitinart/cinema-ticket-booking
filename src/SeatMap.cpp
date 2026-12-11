// Pronar: Nart Aliti
#include "SeatMap.h"

namespace {

bool inBounds(int row, int col) {
    return row >= 0 && row < SeatMap::ROWS && col >= 0 && col < SeatMap::COLS;
}

}  // namespace

SeatMap::SeatMap() = default;

bool SeatMap::isAvailable(int row, int col) const {
    return inBounds(row, col) && !taken[row][col];
}

bool SeatMap::book(int row, int col) {
    if (!isAvailable(row, col)) {
        return false;
    }
    taken[row][col] = true;
    return true;
}

bool SeatMap::release(int row, int col) {
    if (!inBounds(row, col) || !taken[row][col]) {
        return false;
    }
    taken[row][col] = false;
    return true;
}

int SeatMap::availableCount() const {
    int count = 0;
    for (const auto& seats : taken) {
        for (bool isTaken : seats) {
            if (!isTaken) {
                ++count;
            }
        }
    }
    return count;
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
