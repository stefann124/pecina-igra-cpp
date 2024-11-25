#include "CaveMatrix.h"
#include <iostream>
#include <istream>
#include <ios>
#include <sstream>
#include <iosfwd>
#include <fstream>





CaveMatrix::CaveMatrix() :dimension(0) {

}

CaveMatrix::~CaveMatrix() {
	for (std::vector<Cell*> red : matrica) {
		for (Cell* cell : red) {
			delete cell;
		}

		red.clear();

	}

	matrica.clear();

}

void CaveMatrix::addElement(unsigned int x, unsigned int y, char cellType) {
	Cell* newCell = new Cell(x, y, cellType);

	if (cellType == 'A') {
		this->A_xpos = x;
		this->A_xpos = y;
	}

	matrica.at(dimension).push_back(newCell);
}

void CaveMatrix::setDimension(unsigned int dim) {
	if (matrica.empty() || matrica.size() <= dim) {
		std::cerr << "ne moze se pristupiti ovoj dimenziji, nepostojeca" << std::endl;
		throw std::runtime_error("ne moze se pristupiti ovoj dimenziji, nepostojeca");
	}

	this->dimension = dim;
}


unsigned int CaveMatrix::getDimension() {

	return this->dimension;

}

std::vector<Cell*> CaveMatrix::operator[](unsigned int x) {

	if (matrica.empty() || matrica.size() <= x) {
		std::cerr << "ne moze se pristupiti ovoj celiji, previse velik broj" << std::endl;
		throw std::runtime_error("ne moze se pristupiti ovoj celiji, previse velik broj");
		
	}

	return matrica.at(x);

}


//najkomp. dio

void CaveMatrix::addElementToRow(unsigned int dim, unsigned int x, unsigned int y, char cellType) {
	addRowNec(dim); //ako nema taj red dodaje
	this->dimension = dim; //jer se preko ovoga dodaje celija!!!!! koristi ovu kord

	addElement(x, y, cellType);




}

void CaveMatrix::addRowNec(unsigned int dim) {
	if (dim > matrica.size()) {
		std::cerr << "prethodna dim, ne postoji, pa ova ne moze biti setovana" << std::endl;
		return;
	}

	if (dim == matrica.size()) {
		std::vector<Cell*> novVektor;
		this->matrica.push_back(novVektor);
		return;
	} else{
		return;
	}
}

//upis



bool CaveMatrix::movePlayer(char potez) { //bool za quit

	

	if (potez != 'A' && potez != 'W' && potez != 'D' && potez != 'S' && potez != 'q') {
		std::cout << "Pogresna komanda!" << std::endl;
		return false; //nastavlja, dakle quit == false;
	}

	//quit impl
	if (potez == 'q') {
		return true;
	}

	makeMove(potez);
	showMap();
	return false;
	
	

}

void CaveMatrix::makeMove(char potez) {

	//sigurno ispr
	unsigned int x = this->A_xpos;
	unsigned int y = this->A_ypos;
	switch (potez){
		case 'A':
			y = y - 1;
			break;

		case 'D':
			y = y + 1;
			break;
		case 'W':
			x = x - 1;
			break;

		case 'S':
			x = x + 1;
			break;
	}

	std::cout << "ULAZI U MAKEMOVE EXECUTE" << std::endl;
	makeMoveExecute(x, y);

}

void CaveMatrix::makeMoveExecute(unsigned int x, unsigned int y) {
	try{

		if (x >= matrica.size() || y >= matrica.at(0).size() || x < 0 || y < 0) {
			std::cout << "POTEZ NEMOGUC, VAN OKVIRA JE" << std::endl;
			return;
		}


	if (matrica[x][y]->getCellType() == '#') {
		std::cout << "potez nemoguc, tu je zid" << std::endl;
	}

	else {

		if (x >= matrica.size() || y >= matrica.at(0).size() || x < 0 || y < 0) {
			std::cout << "POTEZ NEMOGUC, VAN OKVIRA JE" << std::endl;
			return;
		}

		

		matrica.at(A_xpos).at(A_ypos)->setCellType(' '); //gdje je A trnnt postaje nista
		matrica.at(x).at(y)->setCellType('A');  //A se pomjera na odredjenu poziciju
		A_xpos = x;
		A_ypos = y;

		std::cout << "POZICIJA X: " << x << "POZICIJA Y: " << y << std::endl;

		}
		



	}

	catch (std::exception& e) {
		std::cerr << "ne moze van mape" << std::endl;
	}

}

void CaveMatrix::showMap() {

	for (std::vector<Cell*> red : matrica) {
		for (Cell* cell : red) {
			std::cout << cell->getCellType();
		}

		std::cout << std::endl;

	}

	std::cout << std::endl;

}


void CaveMatrix::addElementNow(unsigned int x, unsigned int y, char cellType) {

	addRowNec(x); // x je red
	Cell* nova = new Cell(x, y, cellType);
	matrica.at(x).push_back(nova);

	if (cellType == 'A'){
	A_xpos = x;
	A_ypos = y;
	A = nova;
	}

}


bool CaveMatrix::checkVictory() {
	bool victory = true;


	for (std::vector<Cell*> red : matrica) {
		for (Cell* cell : red) {
			if (cell->getCellType() == '*') {
				victory = false;
			}
		}

		

	}

	return victory;


}


void CaveMatrix::initMatrix(std::string file_name) {
	std::ifstream file(file_name);

	if (!file) {
		std::cerr << "file nije otvoren" << std::endl;
		throw std::runtime_error("file nije otvoren");
		return;
	}

	std::string token;

	
	unsigned int prviV = 0;
	while (std::getline(file,token)) {
		unsigned int y = 0;
		for (char pojedinacan : token) {

			addElementNow(prviV, y, pojedinacan);

			y++;

		}

		prviV++;
	}

}