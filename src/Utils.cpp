// Pronar: Pashtrik Gegaj
#include "Utils.h"

#include <iostream>

int readInt(const std::string& /*prompt*/, int min, int /*max*/) {
    // TODO(Pashtrik): lexo me std::getline, konverto me std::stoi brenda try/catch,
    // pyet perseri derisa vlera te jete mes min dhe max.
    return min;
}

std::string readLine(const std::string& /*prompt*/) {
    // TODO(Pashtrik)
    return "";
}

std::string formatMoney(long long /*cents*/) {
    // TODO(Pashtrik): 550 -> "5.50 EUR"
    return "";
}

void printSuccess(const std::string& message) {
    // TODO(Pashtrik): ngjyra jeshile "\033[32m" ... "\033[0m"
    std::cout << message << "\n";
}

void printError(const std::string& message) {
    // TODO(Pashtrik): ngjyra e kuqe "\033[31m" ... "\033[0m"
    std::cout << message << "\n";
}
