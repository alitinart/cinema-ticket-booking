#pragma once
// Pronar: Nart Aliti (feature/harta-e-ulseve)
// Harta e ulseve per nje shfaqje: cilat ulese jane te lira dhe cilat te zena.
// Rreshtat jane shkronja (A, B, C, ...), kolonat jane numra (1..COLS).
// Shembull: "C7" = rreshti C, ulesja 7.

#include <array>
#include <string>

class SeatMap {
public:
    static constexpr int ROWS = 8;
    static constexpr int COLS = 10;

    SeatMap();

    bool isAvailable(int row, int col) const;   // a eshte e lire ulesja?
    bool book(int row, int col);                // zene ulesen; false nese eshte e zene ose jashte kufijve
    bool release(int row, int col);             // liro ulesen (kur anulohet bileta)
    int availableCount() const;                 // sa ulese te lira kane mbetur

    // Vizaton hallen ne terminal: ekrani lart, [ ] e lire, [X] e zene.
    void display() const;

    // Kthen tekstin "C7" ne row=2, col=6 (indekse nga 0). False nese teksti nuk eshte valid.
    static bool parseSeat(const std::string& code, int& row, int& col);
    // E kunderta: row=2, col=6 -> "C7".
    static std::string seatLabel(int row, int col);

private:
    std::array<std::array<bool, COLS>, ROWS> taken{};
};
