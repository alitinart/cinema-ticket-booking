// Pronar: Nart Aliti
#include "FileManager.h"
#include "Cinema.h"

bool FileManager::save(const Cinema& /*cinema*/, const std::string& /*dataDir*/) {
    // TODO(Nart): shkruaj movies.csv, showtimes.csv, tickets.csv.
    // Kujdes me presjet brenda titujve (p.sh. "Ah, dashuri").
    return false;
}

bool FileManager::load(Cinema& /*cinema*/, const std::string& /*dataDir*/) {
    // TODO(Nart): lexo CSV-te, rikrijo seatMaps per cdo shfaqje dhe zene uleset
    // nga biletat. Rregullo nextMovieId / nextShowtimeId / nextTicketId.
    // Nese skedaret mungojne, fillo me kinema bosh (mos e rrezo programin).
    return false;
}
