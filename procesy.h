#ifndef PROCESY_H
#define PROCESY_H

#include <unistd.h>
#include <sys/types.h>
#include <string>

struct Pracownik {
	std::string nazwa;
	std::string sciezka;
	pid_t pid;
};

pid_t uruchomProces(const std::string& sciezkaProgramu, const std::string& program);
pid_t uruchomKlienta(int numerKlienta);
bool oczekujNaProces(pid_t pid, const std::string& nazwaProcesu);

#endif
