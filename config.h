#ifndef CONFIG_H
#define CONFIG_H


struct Konfiguracja {
    int X1;
    int X2;
    int X3;
    int X4;
    int X5;

    int liczbaPokojow;
    int maksymalnaLiczbaGosci;
};

bool wczytajKonfiguracje(int argc, char* argv[], Konfiguracja& config);

#endif