#include <iostream>
#include "procesy.h"
#include <cerrno>
#include <sys/wait.h>
#include <cstdio>
#include <string>

pid_t uruchomProces(const std::string& sciezkaProgramu, 
	const std::string& program, int shmID, int liczbaPokojow, int semID) {
	if (shmID < 0 || liczbaPokojow < 0 || semID < 0) {
		std::cerr << "Niepoprawne dane" << std::endl;
		return -1;
	}

	std::string pamiec = std::to_string(shmID);
	std::string pokoje = std::to_string(liczbaPokojow);
	std::string semafory = std::to_string(semID);
	
	pid_t pid = fork();

	if (pid == -1) {
		perror("fork");
		return -1;
	}

	if (pid == 0) {
		execl(sciezkaProgramu.c_str(), program.c_str(), pamiec.c_str(), pokoje.c_str(), semafory.c_str(), static_cast<char*>(nullptr));

		perror("execl");
		_exit(127);
	}

	return pid;
}

pid_t uruchomKlienta(int numerKlienta) {
	std::string numer = std::to_string(numerKlienta);

	pid_t klient = fork();

	if (klient == -1) {
		perror("fork");
		return -1;
	}

	if (klient == 0) {
		execl("./klient", "klient", numer.c_str(), static_cast<char*>(nullptr));

		perror("execl");
		_exit(127);
	}

	return klient;
}

bool oczekujNaProces(pid_t pid, const std::string& nazwaProcesu) {
	if (pid <= 0) {
		std::cerr << "Niepoprawny PID procesu" << nazwaProcesu << std::endl;
		return false;
	}

	int status;
	pid_t wynik;

	do {
		wynik = waitpid(pid, &status, 0);
	} while (wynik == -1 && errno == EINTR);

	if (wynik == -1) {
		perror("waitpid");
		return false;
	}

	if (WIFEXITED(status)) {
		int kod = WEXITSTATUS(status);

		std::cout << "[Kierownik] "
				<< nazwaProcesu
				<< " zakonczyl prace z kodem: "
				<< kod << std::endl;

		return kod == 0;
	}

	if (WIFSIGNALED(status)) {
		std::cerr << "[Kierownik] "
				<< nazwaProcesu
				<< " zakonczony sygnalem: "
				<< WTERMSIG(status) << std::endl;
	}

	return false;
}

void zakonczProcesy(const std::vector<pid_t>& procesy) {
	for (pid_t proces : procesy) {
		if (proces <= 0) continue;

		if (kill(proces, SIGTERM) == -1) {
			if (errno != ESRCH) {
				perror("kill");
			}
		}
	}

	for (pid_t proces : procesy) {
		if (proces <= 0) continue;

		pid_t wynik;

		do {
			wynik = waitpid(proces, nullptr, 0);
		} while (wynik == -1 && errno == EINTR);

		if (wynik == -1) {
			perror("waitpid");
		}
	}
}