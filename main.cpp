#include <windows.h>
#include <conio.h>
#include <iostream>
#include <cstring>
#include <cassert>
#include <cstdio>
#include "Floor.h"
#include "Turtle.h"

using namespace std;

// --- Windows Console Helpers (no std::string or bool) ---

static void gotoxy(int x, int y) {
    COORD c;
    c.X = static_cast<SHORT>(x);
    c.Y = static_cast<SHORT>(y);
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), c);
}

static void setColor(int color) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), static_cast<WORD>(color));
}

static void setCursorVisible(int visible) {
    CONSOLE_CURSOR_INFO info;
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    if (GetConsoleCursorInfo(h, &info)) {
        info.bVisible = (visible != 0) ? TRUE : FALSE;
        SetConsoleCursorInfo(h, &info);
    }
}

// --- Automated Unit Tests (--test) ---

static int run_all_tests() {
    cout << "=== 1. Floor Bounds & Drawing Tests ===" << endl;
    Floor floor(40, 80);
    assert(floor.getRows() == 40);
    assert(floor.getCols() == 80);
    assert(floor.inBounds(0, 0) == 1);
    assert(floor.inBounds(39, 79) == 1);
    assert(floor.inBounds(-1, 0) == 0);
    assert(floor.inBounds(40, 0) == 0);
    assert(floor.inBounds(0, 80) == 0);

    floor.drawCell(2, 3, '*');
    assert(floor.getCell(2, 3) == '*');
    floor.drawCell(-5, 100, '#'); // Out-of-bounds must be ignored safely
    floor.clear();
    assert(floor.getCell(2, 3) == ' ');

    cout << "=== 2. Turtle Movement, Pen State & Bug-Fix Tests ===" << endl;
    Turtle t;
    assert(t.getRow() == 0 && t.getCol() == 0);
    assert(t.getDirection() == 0 && t.isPenDown() == 0);

    // Pen DOWN at (0,0) and move East 5 steps -> draws (0,0)..(0,5)
    t.setPenDown(1, floor);
    assert(t.moveForward(floor, 5) == 5);
    assert(t.getRow() == 0 && t.getCol() == 5);
    for (int c = 0; c <= 5; ++c) {
        assert(floor.getCell(0, c) == '*');
    }

    // Turn right (South), move 3 steps -> draws (1,5)..(3,5)
    t.turnRight();
    assert(t.getDirection() == 1);
    assert(t.moveForward(floor, 3) == 3);
    assert(t.getRow() == 3 && t.getCol() == 5);
    assert(floor.getCell(3, 5) == '*');

    // Pen UP and walk back North over (3,5)..(0,5): must NOT erase '*'
    t.setPenDown(0, floor);
    t.turnRight(); // West
    t.turnRight(); // North
    assert(t.getDirection() == 3);
    assert(t.moveForward(floor, 3) == 3);
    assert(floor.getCell(2, 5) == '*');
    assert(floor.getCell(0, 5) == '*');

    // Bounds clamping: moving 100 steps North from row 0 stops at 0
    assert(t.moveForward(floor, 100) == 0);
    assert(t.getRow() == 0);

    // Brush cycling
    t.cycleBrush();
    assert(t.getBrush() == '#');
    t.reset();
    assert(t.getRow() == 0 && t.getCol() == 0 && t.getBrush() == '*');

    cout << "All Floor & Turtle tests passed!" << endl;
    return 0;
}

// --- Live Terminal Rendering ---

static void setupBigConsole(int* outRows, int* outCols) {
    HWND hwnd = GetConsoleWindow();
    if (hwnd != nullptr) {
        ShowWindow(hwnd, SW_MAXIMIZE);
    }

    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    int winRows = 28;
    int winCols = 100;

    if (GetConsoleScreenBufferInfo(hOut, &csbi)) {
        winRows = csbi.srWindow.Bottom - csbi.srWindow.Top + 1;
        winCols = csbi.srWindow.Right - csbi.srWindow.Left + 1;
    }

    // Reserve 9 rows for header, borders, controls, and status; 6 cols for margins/borders
    int boardRows = winRows - 9;
    int boardCols = winCols - 6;

    if (boardRows < 10) boardRows = 10;
    if (boardRows > 32) boardRows = 32;
    if (boardCols < 20) boardCols = 20;
    if (boardCols > 90) boardCols = 90;

    *outRows = boardRows;
    *outCols = boardCols;
}

static void renderBoard(const Floor& floor, const Turtle& turtle, const char* statusMsg) {
    int rows = floor.getRows();
    int cols = floor.getCols();

    gotoxy(2, 0);
    setColor(11);
    cout << "==================== MECHANICAL TURTLE (LIVE) ====================";

    gotoxy(2, 1);
    setColor(14);
    cout << "Board: " << rows << "x" << cols << "  "
         << "Pos: (" << turtle.getRow() << ", " << turtle.getCol() << ")  "
         << "Dir: " << turtle.getDirectionName() << "  "
         << "Pen: " << (turtle.isPenDown() != 0 ? "DOWN" : "UP  ") << "  "
         << "Brush: [" << turtle.getBrush() << "]      ";

    // Top border
    gotoxy(2, 2);
    setColor(8);
    cout << '+';
    for (int c = 0; c < cols; ++c) cout << '-';
    cout << '+';

    // Grid rows (batch color changes to prevent flicker)
    for (int r = 0; r < rows; ++r) {
        gotoxy(2, 3 + r);
        setColor(8);
        cout << '|';
        int lastColor = 8;
        for (int c = 0; c < cols; ++c) {
            if (r == turtle.getRow() && c == turtle.getCol()) {
                int tColor = (turtle.isPenDown() != 0) ? 10 : 12;
                if (lastColor != tColor) {
                    setColor(tColor);
                    lastColor = tColor;
                }
                cout << turtle.getTurtleIcon();
            } else {
                char cell = floor.getCell(r, c);
                int cColor = (cell != ' ') ? 15 : 7;
                if (lastColor != cColor) {
                    setColor(cColor);
                    lastColor = cColor;
                }
                cout << cell;
            }
        }
        if (lastColor != 8) setColor(8);
        cout << '|';
    }

    // Bottom border
    gotoxy(2, 3 + rows);
    setColor(8);
    cout << '+';
    for (int c = 0; c < cols; ++c) cout << '-';
    cout << '+';

    // Controls legend
    gotoxy(2, 4 + rows);
    setColor(7);
    cout << "[Arrows/WASD] Move  [Q/E] Turn L/R  [P/Space] Pen  [B] Brush";
    gotoxy(2, 5 + rows);
    cout << "[M] Command (5 n)   [C] Clean       [R] Reset      [T] Tests  [ESC] Exit";

    gotoxy(2, 6 + rows);
    setColor(10);
    cout << "Status: " << (statusMsg != nullptr ? statusMsg : "Ready.")
         << "                                        ";
    setColor(7);
}

static void runClassicCommandPrompt(Floor& floor, Turtle& turtle, char* statusMsg, int statusSize) {
    int baseRow = 7 + floor.getRows();
    setCursorVisible(1);
    gotoxy(2, baseRow);
    setColor(14);
    cout << "Command (1=Up 2=Down 3=Right 4=Left 5 <n>=Move 7=Clean): ";
    setColor(7);

    int cmd = 0;
    if (!(cin >> cmd)) {
        cin.clear();
        cin.ignore(1000, '\n');
        snprintf(statusMsg, statusSize, "Invalid command input.");
    } else {
        if (cmd == 1) {
            turtle.setPenDown(0, floor);
            snprintf(statusMsg, statusSize, "Pen is now UP.");
        } else if (cmd == 2) {
            turtle.setPenDown(1, floor);
            snprintf(statusMsg, statusSize, "Pen is now DOWN.");
        } else if (cmd == 3) {
            turtle.turnRight();
            snprintf(statusMsg, statusSize, "Turned right.");
        } else if (cmd == 4) {
            turtle.turnLeft();
            snprintf(statusMsg, statusSize, "Turned left.");
        } else if (cmd == 5) {
            int steps = 0;
            if (cin >> steps) {
                int moved = turtle.moveForward(floor, steps);
                snprintf(statusMsg, statusSize, "Moved %d step(s).", moved);
            } else {
                cin.clear();
                cin.ignore(1000, '\n');
                snprintf(statusMsg, statusSize, "Invalid step count.");
            }
        } else if (cmd == 7) {
            floor.clear();
            turtle.reset();
            snprintf(statusMsg, statusSize, "Floor cleaned & turtle reset.");
        } else {
            snprintf(statusMsg, statusSize, "Unknown command %d.", cmd);
        }
    }

    gotoxy(2, baseRow);
    cout << "                                                                          ";
    setCursorVisible(0);
}

int main(int argc, char* argv[]) {
    if (argc > 1 && strcmp(argv[1], "--test") == 0) {
        return run_all_tests();
    }

    int boardRows = 20;
    int boardCols = 60;
    setupBigConsole(&boardRows, &boardCols);

    Floor floor(boardRows, boardCols);
    Turtle turtle;
    char statusMsg[96];
    snprintf(statusMsg, sizeof(statusMsg), "Press P/Space to put Pen DOWN and Arrows/WASD to draw!");

    system("cls");
    setCursorVisible(0);

    while (1) {
        renderBoard(floor, turtle, statusMsg);
        int ch = _getch();

        if (ch == 0 || ch == 224) {
            int ext = _getch();
            if (ext == 77) { // Right -> East
                turtle.setDirection(0);
                turtle.moveForward(floor, 1);
                snprintf(statusMsg, sizeof(statusMsg), "Moved East.");
            } else if (ext == 80) { // Down -> South
                turtle.setDirection(1);
                turtle.moveForward(floor, 1);
                snprintf(statusMsg, sizeof(statusMsg), "Moved South.");
            } else if (ext == 75) { // Left -> West
                turtle.setDirection(2);
                turtle.moveForward(floor, 1);
                snprintf(statusMsg, sizeof(statusMsg), "Moved West.");
            } else if (ext == 72) { // Up -> North
                turtle.setDirection(3);
                turtle.moveForward(floor, 1);
                snprintf(statusMsg, sizeof(statusMsg), "Moved North.");
            }
        } else if (ch == 27) { // ESC
            break;
        } else if (ch == 'w' || ch == 'W') {
            turtle.setDirection(3);
            turtle.moveForward(floor, 1);
            snprintf(statusMsg, sizeof(statusMsg), "Moved North.");
        } else if (ch == 's' || ch == 'S') {
            turtle.setDirection(1);
            turtle.moveForward(floor, 1);
            snprintf(statusMsg, sizeof(statusMsg), "Moved South.");
        } else if (ch == 'a' || ch == 'A') {
            turtle.setDirection(2);
            turtle.moveForward(floor, 1);
            snprintf(statusMsg, sizeof(statusMsg), "Moved West.");
        } else if (ch == 'd' || ch == 'D') {
            turtle.setDirection(0);
            turtle.moveForward(floor, 1);
            snprintf(statusMsg, sizeof(statusMsg), "Moved East.");
        } else if (ch == 'q' || ch == 'Q') {
            turtle.turnLeft();
            snprintf(statusMsg, sizeof(statusMsg), "Turned left.");
        } else if (ch == 'e' || ch == 'E') {
            turtle.turnRight();
            snprintf(statusMsg, sizeof(statusMsg), "Turned right.");
        } else if (ch == 'p' || ch == 'P' || ch == ' ') {
            turtle.togglePen(floor);
            snprintf(statusMsg, sizeof(statusMsg),
                     turtle.isPenDown() != 0 ? "Pen is now DOWN." : "Pen is now UP.");
        } else if (ch == 'b' || ch == 'B') {
            turtle.cycleBrush();
            snprintf(statusMsg, sizeof(statusMsg), "Brush changed to '%c'.", turtle.getBrush());
        } else if (ch == 'c' || ch == 'C') {
            floor.clear();
            snprintf(statusMsg, sizeof(statusMsg), "Floor cleaned.");
        } else if (ch == 'r' || ch == 'R') {
            turtle.reset();
            snprintf(statusMsg, sizeof(statusMsg), "Turtle reset to (0, 0).");
        } else if (ch == 'm' || ch == 'M') {
            runClassicCommandPrompt(floor, turtle, statusMsg, static_cast<int>(sizeof(statusMsg)));
        } else if (ch == 't' || ch == 'T') {
            system("cls");
            setCursorVisible(1);
            run_all_tests();
            cout << "\nPress any key to return to Turtle Canvas...";
            _getch();
            system("cls");
            setCursorVisible(0);
            snprintf(statusMsg, sizeof(statusMsg), "Unit tests passed.");
        }
    }

    setCursorVisible(1);
    gotoxy(0, 8 + floor.getRows());
    cout << "Exiting Mechanical Turtle. Goodbye!" << endl;
    return 0;
}
