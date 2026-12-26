#include <iostream>
#include <sys/shm.h>

int utworzPamiec(std::size_t rozmiar) {
    if (rozmiar == 0) { 
        std::cerr << "Rozmiar musi byc dodatni" << std::endl;
        return -1;
    }

    int shmID = shmget(IPC_PRIVATE, rozmiar, 0600);

    if (shmID == -1) {
        perror("shmget");
        return -1;
    }

    return shmID;
}

void* podlaczPamiec(int shmID) {
    if (shmID < 0) {
        std::cerr << "Niepoprawna wartosc shmID" << std::endl;
        return nullptr;
    }

    void* adres = shmat(shmID, nullptr, 0);

    if (adres == (void*) -1) {
        perror("shmat");
        return nullptr;
    }

    return adres;
}

bool odlaczPamiec(const void* adres) {
    if (adres == nullptr) {
        std::cerr << "Niepoprawna wartosc adresu" << std::endl;
        return false;
    }

    if (shmdt(adres) == -1) {
        perror("shmdt");
        return false;
    }

    return true;
}

bool usunPamiec(int shmID) {
    if (shmID < 0) {
        std::cerr << "Niepoprana wartosc shmID" << std::endl;
        return false;
    }

    if (shmctl(shmID, IPC_RMID, nullptr) == -1) {
        perror("shmctl");
        return false;
    }

    return true;
}