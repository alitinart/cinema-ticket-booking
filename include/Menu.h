#pragma once
// Pronar: Pashtrik Gegaj (feature/menyte)
// Menyte ne terminal. Menyja kryesore ndan klientin nga administratori.

class Cinema;

class Menu {
public:
    explicit Menu(Cinema& cinema);
    void run();                 // menyja kryesore: 1. Klient  2. Administrator  0. Dil

private:
    void customerMenu();        // shiko filmat, rezervo, anulo biletën
    void adminMenu();           // shto/fshi filma dhe shfaqje, raportet

    Cinema& cinema;
};
