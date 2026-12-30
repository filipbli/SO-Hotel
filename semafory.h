#ifndef SEMAFORY_H
#define SEMAFORY_H

int utworzSemafory(int liczbaSemaforow);
bool ustawSemafor(int semID, int numer, int wartosc);
bool zablokujSemafor(int semID, unsigned short numer);
bool odblokujSemafor(int semID, unsigned short numer);
bool usunSemafory(int semID);

#endif