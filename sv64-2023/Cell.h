#pragma once
#include <iostream>

class Cell {
private:
	unsigned int x;
	unsigned int y;
	char cellType;

public:
	Cell(unsigned int x, unsigned int y, char cellType);

	unsigned int getX() const;
	unsigned int getY() const;
	char getCellType() const;

	void setCellType(char cellType);

	Cell& operator=(const Cell& cell);
	char operator=(const char cellType);



};
