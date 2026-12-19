#include <iostream>
#include <unistd.h>

int main() {
	std::cout << "[Recepcja] Zaczynam prace" << std::endl;

	sleep(5);

	std::cout << "[Recepcja] Koncze prace" << std::endl;
	return 0;
}
