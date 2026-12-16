// Pronar: Nart Aliti
#include "FileManager.h"
#include "Cinema.h"

#include <filesystem>
#include <fstream>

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

bool FileManager::load(Cinema& /*cinema*/, const std::string& /*dataDir*/) {
    // TODO(Nart): lexo CSV-te, rikrijo seatMaps per cdo shfaqje dhe zene uleset
    // nga biletat. Rregullo nextMovieId / nextShowtimeId / nextTicketId.
    // Nese skedaret mungojne, fillo me kinema bosh (mos e rrezo programin).
    return false;
}
