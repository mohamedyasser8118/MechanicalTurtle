#ifndef FLOOR_H
#define FLOOR_H

/**
 * @brief Encapsulates the 2D drawing floor for the Mechanical Turtle.
 *
 * Uses a fixed max grid (50x50) with configurable active dimensions (default 20x40
 * so the live board fits comfortably in a Windows terminal).
 * Uses only C-strings and `int` flags (`1`/`0`) — no `std::string` or `bool`.
 */
class Floor {
public:
    enum Limits {
        MAX_ROWS = 50,
        MAX_COLS = 50
    };

private:
    char grid[MAX_ROWS][MAX_COLS];
    int rows;
    int cols;

public:
    Floor(int rows = 20, int cols = 40);

    int getRows() const;
    int getCols() const;
    int inBounds(int r, int c) const;

    void clear();
    void drawCell(int r, int c, char brush);
    char getCell(int r, int c) const;
};

#endif
