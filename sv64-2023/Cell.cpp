#include "Cell.h"

Cell::Cell(unsigned int x, unsigned int y, char cellType): x(x),y(y),cellType(cellType) {

}

unsigned int Cell::getX() const {
	return x;
}
unsigned int Cell::getY() const {
	return y;
}
char Cell::getCellType() const {
	return cellType;
}

void Cell::setCellType(char cellType) {
	this->cellType = cellType;
}

Cell& Cell::operator=(const Cell& cell) {
	this->cellType = cell.getCellType();

	return *this;
}

char Cell::operator=(const char cellType) {
	this->cellType = cellType;

	return cellType;
}


