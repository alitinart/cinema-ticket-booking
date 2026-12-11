#pragma once
// Pronar: Pashtrik Gegaj (feature/menyte)
// Funksione ndihmese per hyrjen nga perdoruesi dhe formatimin.

#include <string>

// Lexon nje numer te plote mes min dhe max. Pyet perseri nese hyrja nuk eshte valide
// (p.sh. kur perdoruesi shkruan shkronja), pa e rrezuar programin.
int readInt(const std::string& prompt, int min, int max);

// Lexon nje rresht teksti jo bosh.
std::string readLine(const std::string& prompt);

// 550 -> "5.50 EUR"
std::string formatMoney(long long cents);

// Mesazhe me ngjyre (ANSI): jeshile per sukses, e kuqe per gabim.
void printSuccess(const std::string& message);
void printError(const std::string& message);
