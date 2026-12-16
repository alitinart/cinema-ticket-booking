#pragma once
// Klasa kryesore qe mban te gjitha te dhenat e kinemase.
// Secila pjese ka pronarin e vet (shih komentet). Mos ndryshoni nenshkrimet
// e funksioneve pa u marre vesh me ekipin: kjo eshte "kontrata" mes moduleve.

#include <map>
#include <string>
#include <vector>
#include "Movie.h"
#include "SeatMap.h"
#include "Ticket.h"

class Cinema {
public:
    // ---- Filmat dhe shfaqjet (Omer Hoti) ----
    int addMovie(const std::string& title, const std::string& genre,
                 int durationMinutes, const std::string& ageRating);      // kthen id e filmit
    bool removeMovie(int movieId);                                         // false nese ka shfaqje me bileta
    const Movie* findMovie(int movieId) const;                             // nullptr nese nuk ekziston
    const std::vector<Movie>& getMovies() const;
    std::vector<Movie> searchMovies(const std::string& text) const;
    
    int addShowtime(int movieId, const std::string& date,
                    const std::string& time, int hall);                    // kthen id, ose -1 nese filmi s'ekziston
    const Showtime* findShowtime(int showtimeId) const;
    std::vector<Showtime> getShowtimesForMovie(int movieId) const;

    // ---- Rezervimet (Nart Aliti) ----
    SeatMap* seatsFor(int showtimeId);                                     // harta e ulseve per shfaqjen
    int bookSeat(int showtimeId, const std::string& seatCode,
                 TicketType type, const std::string& customerName);        // kthen id e biletes, ose -1
    bool cancelTicket(int ticketId);                                       // liron uleset dhe fshin bileten
    const Ticket* findTicket(int ticketId) const;
    const std::vector<Ticket>& getTickets() const;

    // ---- Raportet (Hadi Kicaj) ----
    long long totalRevenueCents() const;                                   // te ardhurat totale
    long long revenueForMovieCents(int movieId) const;                     // te ardhurat per nje film

    // FileManager (Nart Aliti) lexon dhe shkruan te dhenat private.
    friend class FileManager;

private:
    std::vector<Movie> movies;
    std::vector<Showtime> showtimes;
    std::map<int, SeatMap> seatMaps;   // showtimeId -> harta e ulseve
    std::vector<Ticket> tickets;

    int nextMovieId = 1;
    int nextShowtimeId = 1;
    int nextTicketId = 1;
};
