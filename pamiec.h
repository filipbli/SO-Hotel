#ifndef PAMIEC_H
#define PAMIEC_H

#include <cstddef>

int utworzPamiec(std::size_t rozmiar);
void* podlaczPamiec(int shmID);
bool odlaczPamiec(const void* adres);
bool usunPamiec(int shmID);


#endif