
// Pronar: Pashtrik Gegaj
#include "Utils.h"

#include <iostream>
#include <string>
#include <exception>

int readInt(const std::string& prompt, int min, int max) {
    while (true) {
        std::cout << prompt;
        std::string line;
        if (!std::getline(std::cin, line)) {
            return min;
        }
        try {
            std::size_t used = 0;
            const int value = std::stoi(line, &used);
            if (used == line.size() && value >= min && value <= max) {
                return value;
            }
        } catch (const std::exception&) {
        }
        std::cout << "Shkruaj nje numer nga " << min << " deri ne " << max << ".\n";
    }
}

std::string readLine(const std::string& prompt) {
    while (true) {
        std::cout << prompt;
        std::string line;
        if (!std::getline(std::cin, line)) {
            return "";
        }
        if (line.find_first_not_of(" \t") != std::string::npos) {
            return line;
        }
        std::cout << "Kjo fushe nuk mund te jete bosh.\n";
    }
}

std::string formatMoney(long long cents) {
    const std::string sign = cents < 0 ? "-" : "";
    if (cents < 0) {
        cents = -cents;
    }
    const long long rest = cents % 100;
    return sign + std::to_string(cents / 100) + "." +
           (rest < 10 ? "0" : "") + std::to_string(rest) + " EUR";
}

void printSuccess(const std::string& message) {
    std::cout << "\033[32m" << message << "\033[0m\n";
}

void printError(const std::string& message) {
    std::cout << "\033[31m" << message << "\033[0m\n";
}

