#include "Cinema.h"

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

bool Cinema::removeMovie(int /*movieId*/) {
    // TODO(Omer): fshi filmin vetem nese asnje shfaqje e tij nuk ka bileta te shitura.
    return false;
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

int Cinema::addShowtime(int /*movieId*/, const std::string& /*date*/,
                        const std::string& /*time*/, int /*hall*/) {
    // TODO(Omer): kontrollo qe filmi ekziston; krijo shfaqjen dhe nje SeatMap bosh
    // per te ne `seatMaps`.
    return -1;
}

const Showtime* Cinema::findShowtime(int /*showtimeId*/) const {
    // TODO(Omer)
    return nullptr;
}

std::vector<Showtime> Cinema::getShowtimesForMovie(int /*movieId*/) const {
    // TODO(Omer)
    return {};
}

// =====================================================================
// Rezervimet - Nart Aliti
// =====================================================================

SeatMap* Cinema::seatsFor(int /*showtimeId*/) {
    // TODO(Nart): kthe harten nga `seatMaps`, ose nullptr nese shfaqja s'ekziston.
    return nullptr;
}

int Cinema::bookSeat(int /*showtimeId*/, const std::string& /*seatCode*/,
                     TicketType /*type*/, const std::string& /*customerName*/) {
    // TODO(Nart): parseSeat -> kontrollo qe ulesja eshte e lire -> book() ->
    // krijo Ticket me calculatePrice(type) -> kthe id-ne e biletes.
    return -1;
}

bool Cinema::cancelTicket(int /*ticketId*/) {
    // TODO(Nart): gjej bileten, liro ulesen me release(), fshije nga `tickets`.
    return false;
}

const Ticket* Cinema::findTicket(int /*ticketId*/) const {
    // TODO(Nart)
    return nullptr;
}

const std::vector<Ticket>& Cinema::getTickets() const {
    return tickets;
}

// =====================================================================
// Raportet - Hadi Kicaj
// =====================================================================

long long Cinema::totalRevenueCents() const {
    // TODO(Hadi): mblidh priceCents e te gjitha biletave.
    return 0;
}

long long Cinema::revenueForMovieCents(int /*movieId*/) const {
    // TODO(Hadi): mblidh vetem biletat e shfaqjeve te ketij filmi.
    return 0;
}
