#ifndef TURTLE_H
#define TURTLE_H

#include "Floor.h"

/**
 * @brief Mechanical Turtle with position, direction, pen state, and brush character.
 *
 * Prevents out-of-bounds movement and never erases existing floor marks when the pen is UP.
 * Uses only C-strings and `int` flags (`1`/`0`) — no `std::string` or `bool`.
 */
class Turtle {
private:
    int row;
    int col;
    int direction; // 0 = East (>), 1 = South (v), 2 = West (<), 3 = North (^)
    int penDown;   // 1 = DOWN (drawing), 0 = UP (moving without drawing)
    char brush;    // Drawing character ('*', '#', '@', '+')

public:
    Turtle();

    // --- Getters ---
    int getRow() const;
    int getCol() const;
    int getDirection() const;
    const char* getDirectionName() const;
    char getTurtleIcon() const;
    int isPenDown() const;
    char getBrush() const;

    // --- Actions ---
    void setPenDown(int down, Floor& floor);
    void togglePen(Floor& floor);
    void turnRight();
    void turnLeft();
    void setDirection(int dir);
    void cycleBrush();
    void setBrush(char b);

    // Moves forward `steps` cells safely within `floor` bounds; returns actual steps moved.
    int moveForward(Floor& floor, int steps);
    void reset();
};

#endif
