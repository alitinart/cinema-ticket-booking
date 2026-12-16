// Pronar: Nart Aliti
#include "FileManager.h"
#include "Cinema.h"

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <exception>
#include <vector>

namespace {

// Nese teksti ka presje, thonjeza ose rresht te ri, e fusim ne thonjeza
// dhe i dyfishojme thonjezat brenda: Ah, "dashuri" -> "Ah, ""dashuri"""
std::string csvField(const std::string& text) {
    if (text.find_first_of(",\"\n") == std::string::npos) {
        return text;
    }
    std::string out = "\"";
    for (char c : text) {
        if (c == '"') {
            out += '"';
        }
        out += c;
    }
    return out + "\"";
}

// E kunderta e csvField: ndan nje rresht ne fusha dhe respekton thonjezat.
std::vector<std::string> splitCsv(const std::string& line) {
    std::vector<std::string> fields;
    std::string field;
    bool quoted = false;
    for (std::size_t i = 0; i < line.size(); ++i) {
        const char c = line[i];
        if (quoted) {
            if (c == '"' && i + 1 < line.size() && line[i + 1] == '"') {
                field += '"';   // "" brenda thonjezave = nje thonjeze
                ++i;
            } else if (c == '"') {
                quoted = false;
            } else {
                field += c;
            }
        } else if (c == '"') {
            quoted = true;
        } else if (c == ',') {
            fields.push_back(field);
            field.clear();
        } else {
            field += c;
        }
    }
    fields.push_back(field);
    return fields;
}

using Rows = std::vector<std::vector<std::string>>;

// Lexon rreshtat pas kokes. Mban vetem rreshtat me numrin e duhur te fushave.
// Kthen false nese skedari nuk ekziston.
bool readRows(const std::string& path, std::size_t columns, Rows& rows) {
    std::ifstream file(path);
    if (!file) {
        return false;
    }
    std::string line;
    std::getline(file, line);   // rreshti i pare eshte koka
    while (std::getline(file, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();   // skedar i ruajtur ne Windows
        }
        if (line.empty()) {
            continue;
        }
        std::vector<std::string> fields = splitCsv(line);
        if (fields.size() == columns) {
            rows.push_back(fields);
        }
    }
    return true;
}

bool toInt(const std::string& text, int& out) {
    try {
        std::size_t used = 0;
        out = std::stoi(text, &used);
        return used == text.size();
    } catch (const std::exception&) {
        return false;
    }
}

bool toLongLong(const std::string& text, long long& out) {
    try {
        std::size_t used = 0;
        out = std::stoll(text, &used);
        return used == text.size();
    } catch (const std::exception&) {
        return false;
    }
}

}  // namespace

bool FileManager::save(const Cinema& cinema, const std::string& dataDir) {
    std::error_code error;
    std::filesystem::create_directories(dataDir, error);   // krijon data/ nese mungon

    std::ofstream movies(dataDir + "/movies.csv");
    std::ofstream showtimes(dataDir + "/showtimes.csv");
    std::ofstream tickets(dataDir + "/tickets.csv");
    if (!movies || !showtimes || !tickets) {
        return false;
    }

    movies << "id,title,genre,durationMinutes,ageRating\n";
    for (const Movie& m : cinema.movies) {
        movies << m.id << ',' << csvField(m.title) << ',' << csvField(m.genre) << ','
               << m.durationMinutes << ',' << csvField(m.ageRating) << '\n';
    }

    showtimes << "id,movieId,date,time,hall\n";
    for (const Showtime& s : cinema.showtimes) {
        showtimes << s.id << ',' << s.movieId << ',' << csvField(s.date) << ','
                  << csvField(s.time) << ',' << s.hall << '\n';
    }

    tickets << "id,showtimeId,row,col,type,priceCents,customerName\n";
    for (const Ticket& t : cinema.tickets) {
        tickets << t.id << ',' << t.showtimeId << ',' << t.row << ',' << t.col << ','
                << static_cast<int>(t.type) << ',' << t.priceCents << ','
                << csvField(t.customerName) << '\n';
    }

    return static_cast<bool>(movies) && static_cast<bool>(showtimes) && static_cast<bool>(tickets);
}

bool FileManager::load(Cinema& cinema, const std::string& dataDir) {
    Rows movieRows, showtimeRows, ticketRows;
    if (!readRows(dataDir + "/movies.csv", 5, movieRows)) {
        return false;   // ende nuk ka te dhena te ruajtura: fillojme me kinema bosh
    }
    readRows(dataDir + "/showtimes.csv", 5, showtimeRows);
    readRows(dataDir + "/tickets.csv", 7, ticketRows);

    // I ndertojme te dhenat ne nje kinema te re, qe nje skedar i demtuar
    // te mos e prishe gjysmen e kinemase ekzistuese.
    Cinema loaded;

    for (const auto& r : movieRows) {
        Movie m;
        if (!toInt(r[0], m.id) || !toInt(r[3], m.durationMinutes)) {
            continue;   // rresht i demtuar, e kapercejme
        }
        m.title = r[1];
        m.genre = r[2];
        m.ageRating = r[4];
        loaded.movies.push_back(m);
        loaded.nextMovieId = std::max(loaded.nextMovieId, m.id + 1);
    }

    for (const auto& r : showtimeRows) {
        Showtime s;
        if (!toInt(r[0], s.id) || !toInt(r[1], s.movieId) || !toInt(r[4], s.hall) ||
            loaded.findMovie(s.movieId) == nullptr) {
            continue;
        }
        s.date = r[2];
        s.time = r[3];
        loaded.showtimes.push_back(s);
        loaded.seatMaps[s.id] = SeatMap();
        loaded.nextShowtimeId = std::max(loaded.nextShowtimeId, s.id + 1);
    }

    for (const auto& r : ticketRows) {
        Ticket t;
        int type = 0;
        long long price = 0;
        if (!toInt(r[0], t.id) || !toInt(r[1], t.showtimeId) || !toInt(r[2], t.row) ||
            !toInt(r[3], t.col) || !toInt(r[4], type) || type < 0 || type > 3 ||
            !toLongLong(r[5], price)) {
            continue;
        }
        // Ulesja e biletes zihet perseri ne harten e shfaqjes.
        SeatMap* seats = loaded.seatsFor(t.showtimeId);
        if (seats == nullptr || !seats->book(t.row, t.col)) {
            continue;   // shfaqja nuk ekziston ose ulesja eshte e zene dy here
        }
        t.type = static_cast<TicketType>(type);
        t.priceCents = price;
        t.customerName = r[6];
        loaded.tickets.push_back(t);
        loaded.nextTicketId = std::max(loaded.nextTicketId, t.id + 1);
    }

    cinema = loaded;
    return true;
}
