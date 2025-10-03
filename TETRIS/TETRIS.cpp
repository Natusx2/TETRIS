#include <iostream>
#include <vector>
#include <conio.h>
#include <windows.h>
#include <ctime>
using namespace std;

const int WIDTH = 10;
const int HEIGHT = 20;


enum Colors {
    BLACK = 0,
    BLUE = 1,
    GREEN = 2,
    CYAN = 3,
    RED = 4,
    MAGENTA = 5,
    YELLOW = 6,
    WHITE = 7,
    GRAY = 8,
    LIGHTBLUE = 9,
    LIGHTGREEN = 10,
    LIGHTCYAN = 11,
    LIGHTRED = 12,
    LIGHTMAGENTA = 13,
    LIGHTYELLOW = 14,
    BRIGHTWHITE = 15
};

HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

void setCursor(int x, int y) {
    COORD coord;
    coord.X = x;
    coord.Y = y;
    SetConsoleCursorPosition(hConsole, coord);
}

struct Point {
    int x, y;
};

vector<vector<Point>> tetromino = {
    {{0,0},{1,0},{0,1},{1,1}},
    {{0,0},{-1,0},{1,0},{2,0}},
    {{0,0},{-1,0},{1,0},{0,1}},
    {{0,0},{1,0},{0,1},{-1,1}},
    {{0,0},{-1,0},{0,1},{1,1}},
    {{0,0},{-1,0},{1,0},{-1,1}},
    {{0,0},{-1,0},{1,0},{1,1}}
};

int colors[7] = { YELLOW, CYAN, MAGENTA, GREEN, RED, LIGHTBLUE, LIGHTMAGENTA };

struct Shape {
    vector<Point> blocks;
    int color;
    Point pos;

    Shape() {
        int id = rand() % tetromino.size();
        blocks = tetromino[id];
        color = colors[id];
        pos = { WIDTH / 2, 0 };
    }

    void rotate() {
        for (auto& b : blocks) {
            int tmp = b.x;
            b.x = -b.y;
            b.y = tmp;
        }
    }
};

struct Game {
    int board[HEIGHT][WIDTH];
    Shape current;
    bool gameOver = false;
    int score = 0;

    Game() {
        for (int i = 0;i < HEIGHT;i++)
            for (int j = 0;j < WIDTH;j++)
                board[i][j] = BLACK;
        current = Shape();
    }

    bool checkCollision(Shape s) {
        for (auto b : s.blocks) {
            int nx = s.pos.x + b.x;
            int ny = s.pos.y + b.y;
            if (nx < 0 || nx >= WIDTH || ny >= HEIGHT) return true;
            if (ny >= 0 && board[ny][nx] != BLACK) return true;
        }
        return false;
    }

    void mergeShape() {
        for (auto b : current.blocks) {
            int x = current.pos.x + b.x;
            int y = current.pos.y + b.y;
            if (y >= 0) board[y][x] = current.color;
        }
    }

    void clearLines() {
        for (int i = HEIGHT - 1;i >= 0;i--) {
            bool full = true;
            for (int j = 0;j < WIDTH;j++)
                if (board[i][j] == BLACK) full = false;
            if (full) {
                for (int k = i;k > 0;k--)
                    for (int j = 0;j < WIDTH;j++)
                        board[k][j] = board[k - 1][j];
                for (int j = 0;j < WIDTH;j++) board[0][j] = BLACK;
                score += 100;
                i++;
            }
        }
    }

    void spawn() {
        current = Shape();
        if (checkCollision(current)) gameOver = true;
    }

    void moveLeft() {
        Shape tmp = current;
        tmp.pos.x--;
        if (!checkCollision(tmp)) current = tmp;
    }
    void moveRight() {
        Shape tmp = current;
        tmp.pos.x++;
        if (!checkCollision(tmp)) current = tmp;
    }
    void moveDown() {
        Shape tmp = current;
        tmp.pos.y++;
        if (!checkCollision(tmp)) current = tmp;
        else {
            mergeShape();
            clearLines();
            spawn();
        }
    }
    void rotate() {
        Shape tmp = current;
        tmp.rotate();
        if (!checkCollision(tmp)) current = tmp;
    }

    void draw() {
        setCursor(0, 0);
        cout << "=== TETRIS ===   Score: " << score << "\n";
        cout << "Controls: A=Left D=Right W=Rotate S=Down Q=Quit\n\n";

        for (int i = 0;i < HEIGHT;i++) {
            cout << "|";
            for (int j = 0;j < WIDTH;j++) {
                int cell = board[i][j];
                for (auto b : current.blocks) {
                    int x = current.pos.x + b.x;
                    int y = current.pos.y + b.y;
                    if (x == j && y == i) {
                        cell = current.color;
                        break;
                    }
                }
                if (cell != BLACK) {
                    SetConsoleTextAttribute(hConsole, cell);
                    cout << "[]";
                    SetConsoleTextAttribute(hConsole, WHITE);
                }
                else {
                    cout << " .";
                }
            }
            cout << "|\n";
        }
        for (int j = 0;j < WIDTH * 2 + 2;j++) cout << "-";
        cout << "\n";
    }
};

int main() {
    srand(time(0));
    Game game;
    int tick = 0;


    CONSOLE_CURSOR_INFO cursorInfo;
    GetConsoleCursorInfo(hConsole, &cursorInfo);
    cursorInfo.bVisible = false;
    SetConsoleCursorInfo(hConsole, &cursorInfo);

    while (!game.gameOver) {
        game.draw();

        if (_kbhit()) {
            char cmd = _getch();
            if (cmd == 'a' || cmd == 'A') game.moveLeft();
            else if (cmd == 'd' || cmd == 'D') game.moveRight();
            else if (cmd == 's' || cmd == 'S') game.moveDown();
            else if (cmd == 'w' || cmd == 'W') game.rotate();
            else if (cmd == 'q' || cmd == 'Q') break;
        }

        Sleep(50);
        tick++;
        if (tick % 6 == 0) {
            game.moveDown();
        }
    }

    setCursor(0, HEIGHT + 5);
    cout << "=== GAME OVER ===\n";
    cout << "Your Score: " << game.score << "\n";
    return 0;
}
