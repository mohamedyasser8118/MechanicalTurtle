#include "Turtle.h"

Turtle::Turtle() {
    reset();
}

int Turtle::getRow() const {
    return this->row;
}

int Turtle::getCol() const {
    return this->col;
}

int Turtle::getDirection() const {
    return this->direction;
}

const char* Turtle::getDirectionName() const {
    switch (this->direction) {
        case 0: return "East ";
        case 1: return "South";
        case 2: return "West ";
        case 3: return "North";
        default: return "East ";
    }
}

char Turtle::getTurtleIcon() const {
    switch (this->direction) {
        case 0: return '>';
        case 1: return 'v';
        case 2: return '<';
        case 3: return '^';
        default: return '>';
    }
}

int Turtle::isPenDown() const {
    return this->penDown;
}

char Turtle::getBrush() const {
    return this->brush;
}

void Turtle::setPenDown(int down, Floor& floor) {
    this->penDown = (down != 0) ? 1 : 0;
    if (this->penDown != 0) {
        floor.drawCell(this->row, this->col, this->brush);
    }
}

void Turtle::togglePen(Floor& floor) {
    setPenDown(this->penDown == 0 ? 1 : 0, floor);
}

void Turtle::turnRight() {
    this->direction = (this->direction + 1) % 4;
}

void Turtle::turnLeft() {
    this->direction = (this->direction + 3) % 4;
}

void Turtle::setDirection(int dir) {
    if (dir >= 0 && dir < 4) {
        this->direction = dir;
    }
}

void Turtle::cycleBrush() {
    if (this->brush == '*') this->brush = '#';
    else if (this->brush == '#') this->brush = '@';
    else if (this->brush == '@') this->brush = '+';
    else this->brush = '*';
}

void Turtle::setBrush(char b) {
    this->brush = b;
}

int Turtle::moveForward(Floor& floor, int steps) {
    if (steps <= 0) return 0;

    int dr = 0;
    int dc = 0;
    switch (this->direction) {
        case 0: dc = 1;  break; // East
        case 1: dr = 1;  break; // South
        case 2: dc = -1; break; // West
        case 3: dr = -1; break; // North
        default: break;
    }

    if (this->penDown != 0) {
        floor.drawCell(this->row, this->col, this->brush);
    }

    int moved = 0;
    for (int i = 0; i < steps; ++i) {
        int nextR = this->row + dr;
        int nextC = this->col + dc;
        if (floor.inBounds(nextR, nextC) == 0) {
            break; // Stop safely at wall boundary
        }
        this->row = nextR;
        this->col = nextC;
        ++moved;
        if (this->penDown != 0) {
            floor.drawCell(this->row, this->col, this->brush);
        }
    }
    return moved;
}

void Turtle::reset() {
    this->row = 0;
    this->col = 0;
    this->direction = 0;
    this->penDown = 0;
    this->brush = '*';
}
