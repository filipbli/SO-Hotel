#ifndef PROCESY_H
#define PROCESY_H

#include <unistd.h>
#include <sys/types.h>
#include <string>
#include <vector>

struct Pracownik {
	std::string nazwa;
	std::string sciezka;
	pid_t pid;
};

pid_t uruchomProces(const std::string& sciezkaProgramu, const std::string& program, int shmID, int liczbaPokojow, int semID);
pid_t uruchomKlienta(int numerKlienta);
bool oczekujNaProces(pid_t pid, const std::string& nazwaProcesu);
void zakonczProcesy(const std::vector<pid_t>& procesy);

#endif
