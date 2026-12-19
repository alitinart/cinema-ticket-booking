#include "Cinema.h"
#include <algorithm>
#include <cctype>

// =====================================================================
// Filmat dhe shfaqjet - Omer Hoti
// =====================================================================

int Cinema::addMovie(const std::string& title, const std::string& genre,
    int durationMinutes, const std::string& ageRating) {

    Movie movie;
    movie.id = nextMovieId++;
    movie.title = title;
    movie.genre = genre;
    movie.durationMinutes = durationMinutes;
    movie.ageRating = ageRating;
    movies.push_back(movie);
    return movie.id;
}

bool Cinema::removeMovie(int movieId) {
    if (findMovie(movieId) == nullptr) {
        return false;
    }
    // Nese per kete film eshte shitur qofte edhe nje bilete, nuk e fshijme.
    for (const Ticket& ticket : tickets) {
        const Showtime* showtime = findShowtime(ticket.showtimeId);
        if (showtime != nullptr && showtime->movieId == movieId) {
            return false;
        }
    }
    // Fshi shfaqjet e filmit bashke me sallat e tyre.
    for (auto it = showtimes.begin(); it != showtimes.end();) {
        if (it->movieId == movieId) {
            seatMaps.erase(it->id);
            it = showtimes.erase(it);
        } else {
            ++it;
        }
    }
    // Fshi vete filmin.
    for (auto it = movies.begin(); it != movies.end(); ++it) {
        if (it->id == movieId) {
            movies.erase(it);
            break;
        }
    }
    return true;
}

const Movie* Cinema::findMovie(int movieId) const {
    for (const Movie& movie : movies) {
        if (movie.id == movieId) {
            return &movie;
        }
    }
    return nullptr;
}

const std::vector<Movie>& Cinema::getMovies() const {
    return movies;
} 

namespace {
    // "BatMan" -> "batman", qe kerkimi te mos e dalloje shkronjen e madhe.
    std::string toLower(std::string text) {
        std::transform(text.begin(), text.end(), text.begin(),
       [](unsigned char c) { return static_cast<char>(std::tolower(c)); });

        return text;
    }
    } // namespace
    std::vector<Movie> Cinema::searchMovies(const std::string& text) const {
    const std::string needle = toLower(text);
    std::vector<Movie> result;
    for (const Movie& movie : movies) {
        if (toLower(movie.title).find(needle) != std::string::npos ||
            toLower(movie.genre).find(needle) != std::string::npos) {
            result.push_back(movie);
        }
    }
    return result;
}

int Cinema::addShowtime(int movieId, const std::string& date,
    const std::string& time, int hall) {

    if (findMovie(movieId) == nullptr) {
        return -1; // filmi nuk ekziston
    }
    Showtime showtime;
    showtime.id = nextShowtimeId++;
    showtime.movieId = movieId;
    showtime.date = date;
    showtime.time = time;
    showtime.hall = hall;
    showtimes.push_back(showtime);
    seatMaps[showtime.id] = SeatMap();
    return showtime.id;
}

const Showtime* Cinema::findShowtime(int showtimeId) const {
    for (const Showtime& showtime : showtimes) {
        if (showtime.id == showtimeId) {
            return &showtime;
        }
    }
    return nullptr;
}

std::vector<Showtime> Cinema::getShowtimesForMovie(int movieId) const {
    std::vector<Showtime> result;
    for (const Showtime& showtime : showtimes) {
        if (showtime.movieId == movieId) {
            result.push_back(showtime);
        }
    }
    return result;
}

// =====================================================================
// Rezervimet - Nart Aliti
// =====================================================================

SeatMap* Cinema::seatsFor(int showtimeId) {
    auto it = seatMaps.find(showtimeId);
    if (it == seatMaps.end()) {
        return nullptr;   // kjo shfaqje nuk ekziston
    }
    return &it->second;
}

int Cinema::bookSeat(int showtimeId, const std::string& seatCode,
                     TicketType type, const std::string& customerName) {
    SeatMap* seats = seatsFor(showtimeId);
    if (seats == nullptr) {
        return -1;   // shfaqja nuk ekziston
    }

    int row = 0;
    int col = 0;
    if (!SeatMap::parseSeat(seatCode, row, col)) {
        return -1;   // kodi i ulses eshte gabim, p.sh. "Z99"
    }
    if (!seats->book(row, col)) {
        return -1;   // ulesja eshte e zene
    }

    Ticket ticket;
    ticket.id = nextTicketId++;
    ticket.showtimeId = showtimeId;
    ticket.row = row;
    ticket.col = col;
    ticket.type = type;
    ticket.priceCents = calculatePrice(type);
    ticket.customerName = customerName;
    tickets.push_back(ticket);
    return ticket.id;
}

bool Cinema::cancelTicket(int ticketId) {
    for (auto it = tickets.begin(); it != tickets.end(); ++it) {
        if (it->id == ticketId) {
            SeatMap* seats = seatsFor(it->showtimeId);
            if (seats != nullptr) {
                seats->release(it->row, it->col);   // ulesja behet perseri e lire
            }
            tickets.erase(it);
            return true;
        }
    }
    return false;   // bileta nuk ekziston
}

const Ticket* Cinema::findTicket(int ticketId) const {
    for (const Ticket& ticket : tickets) {
        if (ticket.id == ticketId) {
            return &ticket;
        }
    }
    return nullptr;
}

const std::vector<Ticket>& Cinema::getTickets() const {
    return tickets;
}

// =====================================================================
// Raportet - Hadi Kicaj
// =====================================================================

long long Cinema::totalRevenueCents() const {
    long long total = 0;
    for (const auto& t : tickets) {
        total += t.priceCents;
    }
    return total;
}

long long Cinema::revenueForMovieCents(int movieId) const {
    long long total = 0;
    for (const auto& t : tickets) {
        for (const auto& s : showtimes) {
            if (s.id == t.showtimeId && s.movieId == movieId) {
                total += t.priceCents;
                break;
            }
        }
    }
    return total;
}
