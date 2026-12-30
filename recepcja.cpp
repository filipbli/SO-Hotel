#include <iostream>
#include <unistd.h>
#include <string>

#include "pokoj.h"
#include "pamiec.h"
#include "semafory.h"

int main(int argc, char* argv[]) {
	std::cout << "[Recepcja] Liczba arguemntow" << argc << std::endl;

	if (argc != 4) {
		std::cerr << "[Recepcja] Niepoprawna liczba argumentow" << std::endl;
		return 1;
	}

	int shmID = std::stoi(argv[1]);
	int liczbaPokojow = std::stoi(argv[2]);
	int semID = std::stoi(argv[3]);

	std::cout << "[Recepcja] Zaczynam prace" << std::endl;
	std::cout << "[Recepcja] Liczba pokojow: " << liczbaPokojow << std::endl;

	void* adres = podlaczPamiec(shmID);

	if (adres == nullptr) {
		std::cerr << "Niepoprawny wskaznik" << std::endl;
		return 1;
	}

	Pokoj* pokoje = static_cast<Pokoj*>(adres);

	if (!zablokujSemafor(semID, 0)) {
		std::cerr << "Nieprawidlowe zablokowanie semafora" << std::endl;
		odlaczPamiec(adres);

		return 1;
	}

	Pokoj* znalezionyPokoj = znajdzPokoj(pokoje, liczbaPokojow, 2);

	if (znalezionyPokoj != nullptr && zakwateruj(znalezionyPokoj, 2)) {
		std::cout << "[Recepcja] Poprawnie zakwaterowani pokoj numer: " << znalezionyPokoj->numer << std::endl;
	} else {
		std::cout << "[Recepcja] Nie udalo sie zakwaterowac pokoju" << std::endl;
	}

	if (!odblokujSemafor(semID, 0)) {
		std::cerr << "Nieprawidlowe odblokowanie semafora" << std::endl;
		odlaczPamiec(adres);

		return 1;
	}

	int kodZakonczenia = 0;

	if (odlaczPamiec(adres)) {
		std::cout << "[Recepcja] Poprawnie odlaczono pamiec" << std::endl;
	} else {
		std::cout << "[Recepcja] Blad przy odlaczaniu pamieci" << std::endl;
		kodZakonczenia = 1;
	}

	std::cout << "[Recepcja] Koncze prace" << std::endl;
	return kodZakonczenia;
}
