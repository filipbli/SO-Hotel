#include <iostream>
#include "config.h"

bool wczytajLiczbe(const std::string& tekst, int& wynik) {
    try {
        std::size_t pozycja = 0;

        int liczba = std::stoi(tekst, &pozycja);

        if (pozycja != tekst.size()) {
            return false;
        }

        if (liczba < 0 || liczba > 10000) {
            return false;
        }

        wynik = liczba;
        return true;

    } catch (const std::invalid_argument) {
        return false;
    } catch (const std::out_of_range) {
        return false;
    }
}

bool wczytajKonfiguracje(int argc, char* argv[], Konfiguracja& config) {
    if (argc != 6) {
        std::cerr << "Niepoprawna liczba argumentow" << std::endl;
        return false;
    }

    if(!wczytajLiczbe(argv[1], config.X1) ||
        !wczytajLiczbe(argv[2], config.X2) ||
        !wczytajLiczbe(argv[3], config.X3) ||
        !wczytajLiczbe(argv[4], config.X4) || 
        !wczytajLiczbe(argv[5], config.X5)) {

        std::cerr << "Niepoprawne argumenty X1-X5" << std::endl;
        return false;
    }
    
    config.liczbaPokojow = config.X1 + config.X2 + config.X3 + config.X4 + config.X5;

    if (config.liczbaPokojow <= 0 || config.liczbaPokojow > 60000) {
        std::cerr << "Niepoprawna liczba pokojow" << std::endl;
        return false;
    }

    config.maksymalnaLiczbaGosci = config.X1 + config.X2 * 2 + config.X3 * 3 + 
        config.X4 * 4 + config.X5 * 6;
    
    return true;
}