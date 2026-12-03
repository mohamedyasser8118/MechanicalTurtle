#include "Floor.h"

Floor::Floor(int rows, int cols) {
    this->rows = (rows > 0 && rows <= MAX_ROWS) ? rows : 40;
    this->cols = (cols > 0 && cols <= MAX_COLS) ? cols : 80;
    clear();
}

int Floor::getRows() const {
    return this->rows;
}

int Floor::getCols() const {
    return this->cols;
}

int Floor::inBounds(int r, int c) const {
    return (r >= 0 && r < this->rows && c >= 0 && c < this->cols) ? 1 : 0;
}

void Floor::clear() {
    for (int r = 0; r < MAX_ROWS; ++r) {
        for (int c = 0; c < MAX_COLS; ++c) {
            this->grid[r][c] = ' ';
        }
    }
}

void Floor::drawCell(int r, int c, char brush) {
    if (inBounds(r, c) != 0) {
        this->grid[r][c] = brush;
    }
}

char Floor::getCell(int r, int c) const {
    if (inBounds(r, c) == 0) return ' ';
    return this->grid[r][c];
}
