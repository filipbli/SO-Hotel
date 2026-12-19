#include <iostream>
#include <new>
#include <vector>

#include "pokoj.h"
#include "config.h"
#include "procesy.h"

int main(int argc, char* argv[]) {
    Konfiguracja config{};

    if (!wczytajKonfiguracje(argc, argv, config)) {
        return 1;
    }

    Pokoj* pokoje = new (std::nothrow) Pokoj[config.liczbaPokojow];

    if (pokoje == nullptr) {
        std::cerr << "Blad alokacji pamieci" << std::endl;
        return 1;
    }

    int utworzonePokoje = 0;

    //Generowanie pokojów
    if (!generujPokoje(pokoje, config.X1, TypPokoju::JEDNOOSOBOWY, 1, 150.0, 
        config.liczbaPokojow, utworzonePokoje) ||
        !generujPokoje(pokoje, config.X2, TypPokoju::DWUOSOBOWY, 2, 250.0,
        config.liczbaPokojow, utworzonePokoje) ||
        !generujPokoje(pokoje, config.X3, TypPokoju::DWUOSOBOWY_DOSTAWKA, 3, 300.0,
        config.liczbaPokojow, utworzonePokoje) ||
        !generujPokoje(pokoje, config.X4, TypPokoju::CZTEROOSOBOWY, 4, 400.0,
        config.liczbaPokojow, utworzonePokoje) ||
        !generujPokoje(pokoje, config.X5, TypPokoju::APARTAMENT, 5, 600.0,
        config.liczbaPokojow, utworzonePokoje)) {

        std::cerr << "Blad generowania pokoji hotelowych" << std::endl;

        delete[] pokoje;
        pokoje = nullptr;
        return 1;
    }

    std::cout << "Poprawne utworzenie pokojow hotelowych" << std::endl;
    std::cout << "Liczba pokojow: " << config.liczbaPokojow << std::endl;

    for (std::size_t i = 0; i < config.liczbaPokojow; i++) {
        wyswietlPokoj(pokoje[i]);
    }

    //Otwieranie Hotelu -> tworzenie procesow zarzadzajacych hotelem
    std::cout << "[Kierownik] Otwieram Hotel " << std::endl;

    int kodZakonczenia = 0;

    //Recepcja
    pid_t pidRecepcja = uruchomProces("./recepcja", "recepcja");

    //Kucharz
    pid_t pidKucharz = uruchomProces("./kucharz", "kucharz");
    
    //Obsluga pieter
    pid_t pidObslugaPieter = uruchomProces("./obsluga_pieter", "obsluga_pieter");

    //Obsluga Techniczna
    pid_t pidObslugaTechniczna = uruchomProces("./obsluga_techniczna", "obsluga_techniczna");

    //Klienci
    std::vector<pid_t> klienci;

    for (int i = 0; i < 5; i++) {
        pid_t klient = uruchomKlienta(i);

        if (klient == -1) {
            kodZakonczenia = 1;
            continue;
        }

        klienci.push_back(klient);
    }

    //Zakonczenie Recepcji
    if (!oczekujNaProces(pidRecepcja, "Recepcja")) {
        kodZakonczenia = 1;
    }

    //Zakonczenie Kucharz
    if (!oczekujNaProces(pidKucharz, "Kucharz")) {
        kodZakonczenia = 1;
    }

    //Zakonczenie Obsluga pieter
    if (!oczekujNaProces(pidObslugaPieter, "Obsluga pieter")) {
        kodZakonczenia = 1;
    }

    if (!oczekujNaProces(pidObslugaTechniczna, "Obsluga techniczna")) {
        kodZakonczenia = 1;
    }

    for (pid_t klient : klienci) {
        if (!oczekujNaProces(klient, "Klient")) {
            kodZakonczenia = 1;
        }
    }

    std::cout << "[Kierownik] Zamykam hotel" << std::endl;

    delete[] pokoje;
    pokoje = nullptr;

    return kodZakonczenia;
}
