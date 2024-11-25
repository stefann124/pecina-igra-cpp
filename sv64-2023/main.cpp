#include "CaveMatrix.h"

void initCave(CaveMatrix& cave) {

	cave.addElementNow(0, 0, '#');
	cave.addElementNow(0, 1, '#');
	cave.addElementNow(0, 2, ' ');
	cave.addElementNow(1, 0, '*');
	cave.addElementNow(1, 1, 'A');
	cave.addElementNow(1, 2, '#');
	cave.addElementNow(2, 0, '#');
	cave.addElementNow(2, 1, '*');
	cave.addElementNow(2, 2, '#');


}

int main() {

	CaveMatrix matrix = CaveMatrix();
	//initCave(matrix);
	matrix.initMatrix("pecina_primer1.txt");
	std::cout << "A: LIJEVO" << std::endl;
	std::cout << "D: DESNO" << std::endl;
	std::cout << "S: DOLJE" << std::endl;
	std::cout << "W: GORE" << std::endl;
	std::cout << "q: IZLAZ" << std::endl;

	std::cout << std::endl;

	matrix.showMap();
	while (true) {
		std::cout << "ukucajte izbor" << std::endl;
		
		char izbor;
		std::cin >> izbor;
		bool quit = matrix.movePlayer(izbor);

		if (quit == true) {
			break;
		}


		if (matrix.checkVictory()) {
			std::cout << "DOBILI STE" << std::endl;
			//initCave(matrix);
			std::cout << "KLIKNITE BILO KOJE DUGME ZA IZLAZAK" << std::endl;
			char bes;
			std::cin >> bes;
			break;


		}

	}


	return 0;
}