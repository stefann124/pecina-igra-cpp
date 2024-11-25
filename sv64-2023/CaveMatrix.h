#pragma once
#include <iostream>
#include <vector>
#include "Cell.h"

class CaveMatrix {
private:
	unsigned int dimension;
	std::vector<std::vector<Cell*>> matrica;

	unsigned int A_xpos;
	unsigned int A_ypos;
	Cell* A;

public:
	CaveMatrix();
	~CaveMatrix();

	void addElement(unsigned int x, unsigned int y, char cellType);
	//void addRow(std::vector<Cell*> red);
	void addElementToRow(unsigned int dim, unsigned int x, unsigned int y, char cellType);
	void addRowNec(unsigned int dim);

	void setDimension(unsigned int dim);
	unsigned int getDimension();

	std::vector<Cell*> operator[](unsigned int x);

	//void initMatrix(std::string file_name);

	bool movePlayer(char potez);

	void makeMove(char potez);

	void makeMoveExecute( unsigned int x, unsigned  int y);

	void showMap();

	void addElementNow(unsigned int x, unsigned int y,  char cellType);

	bool checkVictory();

	void initMatrix(std::string file_name);

};
