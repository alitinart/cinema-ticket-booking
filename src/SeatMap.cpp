// Pronar: Nart Aliti
#include "SeatMap.h"

#include <cctype>
#include <iostream>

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
    // Cdo ulese zen 4 karaktere ("[ ] "), rreshti fillon me 5 ("  A  ").
    const int rowPrefix = 5;
    const int hallWidth = COLS * 4 - 1;
    const std::string screen = " EKRANI ";
    const int sidePadding = (hallWidth - static_cast<int>(screen.size())) / 2;

    std::cout << "\n" << std::string(rowPrefix, ' ')
              << std::string(sidePadding, '=') << screen
              << std::string(hallWidth - sidePadding - static_cast<int>(screen.size()), '=')
              << "\n\n";

    for (int row = 0; row < ROWS; ++row) {
        std::cout << "  " << static_cast<char>('A' + row) << "  ";
        for (int col = 0; col < COLS; ++col) {
            std::cout << (taken[row][col] ? "[X]" : "[ ]");
            if (col < COLS - 1) {
                std::cout << ' ';
            }
        }
        std::cout << '\n';
    }

    // Numrat e kolonave, te qendruar poshte cdo uleseje.
    std::cout << std::string(rowPrefix, ' ');
    for (int col = 0; col < COLS; ++col) {
        const std::string number = std::to_string(col + 1);
        std::cout << (number.size() == 1 ? " " + number + " " : number + " ");
        if (col < COLS - 1) {
            std::cout << ' ';
        }
    }

    std::cout << "\n\n  [ ] e lire   [X] e zene   Te lira: "
              << availableCount() << "/" << ROWS * COLS << "\n\n";
}

bool SeatMap::parseSeat(const std::string& code, int& row, int& col) {
    // Heq hapesirat ne fillim dhe ne fund, p.sh. " c7 " -> "c7".
    const auto first = code.find_first_not_of(" \t");
    if (first == std::string::npos) {
        return false;
    }
    const auto last = code.find_last_not_of(" \t");
    const std::string s = code.substr(first, last - first + 1);

    // Shkronja e rreshtit + 1 ose 2 shifra per numrin e ulses.
    if (s.size() < 2 || s.size() > 3) {
        return false;
    }

    const char letter = static_cast<char>(std::toupper(static_cast<unsigned char>(s[0])));
    const int parsedRow = letter - 'A';
    if (parsedRow < 0 || parsedRow >= ROWS) {
        return false;
    }

    int number = 0;
    for (std::size_t i = 1; i < s.size(); ++i) {
        if (!std::isdigit(static_cast<unsigned char>(s[i]))) {
            return false;
        }
        number = number * 10 + (s[i] - '0');
    }
    if (number < 1 || number > COLS) {
        return false;
    }

    row = parsedRow;
    col = number - 1;
    return true;
}

std::string SeatMap::seatLabel(int row, int col) {
    if (!inBounds(row, col)) {
        return "";
    }
    return std::string(1, static_cast<char>('A' + row)) + std::to_string(col + 1);
}
