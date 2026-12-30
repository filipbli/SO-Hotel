#include <iostream>
#include <new>
#include <vector>

#include "pokoj.h"
#include "config.h"
#include "procesy.h"
#include "pamiec.h"
#include "semafory.h"

std::vector<Pracownik> pracownicy {
	{"recepcja", "./recepcja", -1},
	{"kucharz", "./kucharz", -1},
	{"obsluga_pieter", "./obsluga_pieter", -1},
	{"obsluga_techniczna", "./obsluga_techniczna", -1}
};

int main(int argc, char* argv[]) {
    Konfiguracja config{};

    if (!wczytajKonfiguracje(argc, argv, config)) {
        return 1;
    }

    std::size_t rozmiar = config.liczbaPokojow * sizeof(Pokoj);

    int shmID = utworzPamiec(rozmiar);

    if (shmID == -1) {
        return 1;
    }

    void* adres = podlaczPamiec(shmID);

    if (adres == nullptr) {
        usunPamiec(shmID);
        return 1;
    }

    Pokoj* pokoje = new (adres) Pokoj[config.liczbaPokojow]{};

    int semID = utworzSemafory(1);

    if (semID == -1) {
        odlaczPamiec(adres);
        usunPamiec(shmID);
        pokoje = nullptr;
        return 1;
    }

    if (!ustawSemafor(semID, 0, 1)) {
        odlaczPamiec(adres);
        usunPamiec(shmID);
        usunSemafory(semID);
        pokoje = nullptr;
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
        !generujPokoje(pokoje, config.X5, TypPokoju::APARTAMENT, 6, 600.0,
        config.liczbaPokojow, utworzonePokoje)) {

        std::cerr << "Blad generowania pokoji hotelowych" << std::endl;

        odlaczPamiec(adres);
        usunPamiec(shmID);
        usunSemafory(semID);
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

    std::vector<pid_t> procesy;

    //Tworzenie dzialow hotelu
    for (Pracownik& pracownik : pracownicy) {
        pracownik.pid = uruchomProces(pracownik.sciezka, pracownik.nazwa, shmID, config.liczbaPokojow, semID);

        if (pracownik.pid == -1) {
            zakonczProcesy(procesy);

            odlaczPamiec(adres);
            usunPamiec(shmID);
            usunSemafory(semID);
            pokoje = nullptr;

            return 1;
        }

        procesy.push_back(pracownik.pid);
    }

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

    //Oczekiwanie na zakonczenie procesu klientow
    for (pid_t klient : klienci) {
        if (!oczekujNaProces(klient, "Klient")) {
            kodZakonczenia = 1;
        }
    }

    //Oczekiwanie na zakonczenie dzialow hotelu
    for (const Pracownik& pracownik : pracownicy) {
        if (pracownik.pid == -1) {
            continue;
        }

        if (!oczekujNaProces(pracownik.pid, pracownik.nazwa)) {
            kodZakonczenia = 1;
        }
    }

    std::cout << "[Kierownik] Stan hotelu: " << std::endl;
    
    for (std::size_t i = 0; i < config.liczbaPokojow; i++) {
        wyswietlPokoj(pokoje[i]);
    }

    if (odlaczPamiec(adres)) {
        std::cout << "[Kierownik] Poprawnie odlaczono pamiec" << std::endl;
    } else {
        std::cout << "[Kierownik] Blad przy odlaczaniu pamieci" << std::endl;
        kodZakonczenia = 1;
    }

    if (usunPamiec(shmID)) {
        std::cout << "[Kierownik] Poprawnie usunieto pamiec" << std::endl;
    } else {
        std::cout << "[Kierownik] Blad przy usuwaniu pamieci" << std::endl;
        kodZakonczenia = 1;
    }

    if (usunSemafory(semID)) {
        std::cout << "[Kierownik] Poprawnie usunieto semafory" << std::endl;
    } else {
        std::cout << "[Kierownik] Blad przy usuwaniu semaforow" << std::endl;
        kodZakonczenia = 1;
    }

    std::cout << "[Kierownik] Zamykam hotel" << std::endl;

    return kodZakonczenia;
}
