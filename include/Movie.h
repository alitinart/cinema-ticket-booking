#pragma once
// Pronar: Omer Hoti (feature/filmat)
// Te dhenat per nje film dhe per nje shfaqje (orari kur shfaqet filmi).

#include <string>

struct Movie {
    int id = 0;
    std::string title;          // titulli
    std::string genre;          // zhanri, p.sh. "Aksion"
    int durationMinutes = 0;    // kohezgjatja ne minuta
    std::string ageRating;      // kufiri i moshes, p.sh. "12+"
};

struct Showtime {
    int id = 0;
    int movieId = 0;
    std::string date;           // formati "YYYY-MM-DD"
    std::string time;           // formati "HH:MM"
    int hall = 1;               // numri i salles
};
