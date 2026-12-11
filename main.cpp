#include <iostream>
#include <new>

#include "pokoj.h"
#include "config.h"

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
    
    //Testowanie odnalezenia wolnego pokoju i zakwaterowanie go
    int liczbaGosci = 2;

    Pokoj* znaleziony = znajdzPokoj(pokoje, config.liczbaPokojow, liczbaGosci);

    if (znaleziony != nullptr) {
        if(zakwateruj(znaleziony, liczbaGosci)) {
            std::cout << "Przydzielono pokoj numer: " << znaleziony->numer << std::endl;
        } else {
            std::cout << "Blad zakwaterowania" << std::endl;
        }
    } else {
        std::cout << "Brak wolnych pokojow" << std::endl;
    }

    for (std::size_t i = 0; i < config.liczbaPokojow; i++) {
        wyswietlPokoj(pokoje[i]);
    }

    delete[] pokoje;
    pokoje = nullptr;

    return 0;
}