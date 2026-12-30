#include <iostream>
#include <cerrno>
#include <cstdio>
#include <sys/sem.h>
#include <sys/types.h>
#include <sys/ipc.h>

#include "semafory.h"

union semun {
    int val;
    struct semid_ds* buf;
    unsigned short* array; 
};

int utworzSemafory(int liczbaSemaforow) {
    if (liczbaSemaforow <= 0) {
        std::cerr << "Nieprawidlowa liczba semaforow" << std::endl;
        return -1;
    }

    int semID = semget(IPC_PRIVATE, liczbaSemaforow, 0600);

    if (semID == -1) {
        perror("semget");
        return -1;
    }

    return semID;
}

bool ustawSemafor(int semID, int numer, int wartosc) {
    if (semID < 0 || numer < 0 || wartosc < 0) {
        std::cerr << "Nieprawidlowe parametry semafora" << std::endl;
        return false;
    }

    union semun argument;

    argument.val = wartosc;

    if (semctl(semID, numer, SETVAL, argument) == -1) {
        perror("semctl SETVAL");
        return false;
    }

    return true;
}

bool zablokujSemafor(int semID, unsigned short numer) {
    struct sembuf operacja;

    operacja.sem_num = numer;
    operacja.sem_op = -1;
    operacja.sem_flg = SEM_UNDO;

    int wynik;

    do {
        wynik = semop(semID, &operacja, 1);
    } while (wynik == -1 && errno == EINTR);

    if (wynik == -1) {
        perror("semop blokowania");
        return false;
    }

    return true;
}

bool odblokujSemafor(int semID, unsigned short numer) {
    struct sembuf operacja;

    operacja.sem_num = numer;
    operacja.sem_op = 1;
    operacja.sem_flg = SEM_UNDO;

    int wynik;

    do {
        wynik = semop(semID, &operacja, 1);
    } while (wynik == -1 && errno == EINTR);

    if (wynik == -1) {
        perror("semop odblokowania");
        return false;
    }

    return true;
}

bool usunSemafory(int semID) {
    if (semctl(semID, 0, IPC_RMID) == -1) {
        perror("semctl IPC_RMID");
        return false;
    }

    return true;
}

