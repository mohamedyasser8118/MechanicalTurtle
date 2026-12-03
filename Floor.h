#ifndef FLOOR_H
#define FLOOR_H

/**
 * @brief Encapsulates the 2D drawing floor for the Mechanical Turtle.
 *
 * Uses a fixed max grid (100x100) with configurable active dimensions (default 40x80).
 * Uses only C-strings and `int` flags (`1`/`0`) — no `std::string` or `bool`.
 */
class Floor {
public:
    enum Limits {
        MAX_ROWS = 100,
        MAX_COLS = 100
    };

private:
    char grid[MAX_ROWS][MAX_COLS];
    int rows;
    int cols;

public:
    Floor(int rows = 40, int cols = 80);

    int getRows() const;
    int getCols() const;
    int inBounds(int r, int c) const;

    void clear();
    void drawCell(int r, int c, char brush);
    char getCell(int r, int c) const;
};

#endif
