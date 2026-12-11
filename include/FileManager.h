#pragma once
// Pronar: Nart Aliti (feature/ruajtja-ne-skedare)
// Ruan dhe ngarkon te dhenat ne skedare CSV ne dosjen data/:
//   movies.csv, showtimes.csv, tickets.csv
// Uleset e zena rindertohen nga tickets.csv gjate ngarkimit.

#include <string>

class Cinema;

class FileManager {
public:
    static bool save(const Cinema& cinema, const std::string& dataDir);
    static bool load(Cinema& cinema, const std::string& dataDir);
};
