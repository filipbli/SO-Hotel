#include <iostream>
#include <string>
#include "pokoj.h"

std::string nazwaTypu(TypPokoju typ) {
    switch(typ) {
        case TypPokoju::JEDNOOSOBOWY:
            return "Jednoosobowy";
        case TypPokoju::DWUOSOBOWY:
            return "Dwuosobowy";
        case TypPokoju::DWUOSOBOWY_DOSTAWKA;
            return "Dwuosobowy z dostawka";
        case TypPokoju::CZTEROOSOBOWY:
            return "Czteroosobowy";
        case TypPokoju::APARTAMENT:
            return "Apartament";
        default:
            return "Unknown";
    }
}

std::string nazwaStanu(StanPokoju stan) {
    switch(stan) {
        case StanPokoju::WOLNY:
            return "Wolny";
        case StanPokoju::ZAJETY:
            return "Zajety";
        case StanPokoju::SPRZATANIE:
            return "Sprzatanie";
        case StanPokoju::AWARIA:
            return "Awaria";
        default:
            return "Unknown";
    }
}

bool generujPokoje(Pokoj* pokoje, int ilosc, TypPokoju typ,
    int pojemnosc, double cena, int liczbaPokojow, int& utworzonePokoje) {

    if (pokoje == nullptr) {
        std::cerr << "Niepoprawny wskaznik" << std::endl;
        return false;
    }

    if (ilosc < 0 || liczbaPokojow <= 0 || utworzonePokoje < 0 || utworzonePokoje > liczbaPokojow) {
        std::cerr << "Nieprawidlowe parametry" << std::endl;
        return false;
    }

    if (ilosc > liczbaPokojow - utworzonePokoje) {
        std::cerr << "Brak miejsca w tablicy" << std::endl;
        return false;
    }
    
    for (std::size_t i = utworzonePokoje; i < ilosc + utworzonePokoje; i++) {
        pokoje[i].numer = i;
        pokoje[i].typ = typ;
        pokoje[i].pojemnosc = pojemnosc;
        pokoje[i].liczbaGosci = 0;
        pokoje[i].cena = cena;
        pokoje[i].stan = StanPokoju::WOLNY;
    }

    utworzonePokoje += ilosc;

    return true;
}

Pokoj* znajdzPokoj(Pokoj* pokoje, int liczbaPokojow, int liczbaGosci) {
    if (pokoje == nullptr) {
        std::cerr << "Nieprawidlowy wskaznik" << std::endl;
        return nullptr;
    }

    if (liczbaPokojow <= 0 || liczbaGosci <= 0 || liczbaGosci > 6) {
        std::cerr << "Nieprawidlowe parametry" << std::endl;
        return nullptr;
    }

    for (std::size_t i = 0; i < liczbaPokojow; i++) {
        if (pokoje[i].stan == StanPokoju::WOLNY && pokoje[i].pojemnosc >= liczbaGosci) {
            return &pokoje[i];
        }
    }

    return nullptr;
}

bool zakwateruj(Pokoj* pokoj, int liczbaGosci) {
    if (pokoj == nullptr) {
        std::cerr << "Nieprawidlowy wskaznik" << std::endl;
        return false;
    }

    if (liczbaGosci <= 0 || liczbaGosci > 6) {
        std::cerr << "Nieprawidlowe parametry" << std::endl;
        return false;
    }

    if (pokoj->stan == StanPokoju::WOLNY && pokoj->pojemnosc >= liczbaGosci) {
        pokoj->stan = StanPokoju::ZAJETY;
        pokoj->liczbaGosci = liczbaGosci;
        return true;
    }

    return false;
}

bool wykwateruj(Pokoj* pokoj) {
    if (pokoj == nullptr) {
        std::cerr << "Nieprawidlowy wskaznik" << std::endl;
        return false;
    }

    if (pokoj->stan == StanPokoju::ZAJETY) {
        pokoj->stan = StanPokoju::SPRZATANIE;
        pokoj->liczbaGosci = 0;
        return true;
    }

    return false;
}

void wyswietlPokoj(const Pokoj& pokoj) {
	std::cout << "Pokoj numer: "
		  << pokoj.numer
		  << " | typ: "
		  << nazwaTypu(pokoj.typ)
		  << " | pojemnosc/liczbaGosci: "
		  << pokoj.pojemnosc << "/" << pokoj.liczbaGosci
		  << " | cena: "
		  << pokoj.cena
		  << " | stan: "
		  << nazwaStanu(pokoj.stan) << std::endl;
}