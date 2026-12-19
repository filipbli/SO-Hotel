#include <iostream>
#include <unistd.h>

int main() {
	std::cout << "[Klient] Zameldowuje sie w Hotelu" << std::endl;

	sleep(5);

	std::cout << "[Klient] Wymeldowuje sie z Hotelu" << std::endl;
	return 0;
}
