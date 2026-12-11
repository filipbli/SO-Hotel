#ifndef POKOJ_H
#define POKOJ_H

enum class TypPokoju {
    JEDNOOSOBOWY,
    DWUOSOBOWY,
    DWUOSOBOWY_DOSTAWKA,
    CZTEROOSOBOWY,
    APARTAMENT
};

enum class StanPokoju {
    WOLNY,
    ZAJETY,
    SPRZATANIE,
    AWARIA
};

struct Pokoj {
    int numer;
    TypPokoju typ;
    int pojemnosc;
    int liczbaGosci;
    double cena;
    StanPokoju stan;
};

bool generujPokoje(Pokoj* pokoje, int ilosc, TypPokoju typ,
                    int pojemnosc, double cena, int liczbaPokojow, int& utworzonePokoje);

Pokoj* znajdzPokoj(Pokoj* pokoje, int liczbaPokojow, int liczbaGosci);
bool zakwateruj(Pokoj* pokoj, int liczbaGosci);
bool wykwateruj(Pokoj* pokoj);
bool posprzataj(Pokoj* pokoj);
void wyswietlPokoj(const Pokoj& pokoj);

#endif