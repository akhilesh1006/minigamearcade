#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <string>
#include <iomanip>
#include <conio.h>
#include <windows.h>

using namespace std;

enum Color {
    GREY   = 7,
    YELLOW = 14,
    CYAN   = 11,
    RED    = 12,
    BLUE   = 9,
    GREEN  = 10,
    DKGRN  = 2,
    ORANGE = 6
};

class Console {
public:
    static void clear() { system("cls"); }

    static void gotoxy(int x, int y) {
        COORD c = { (SHORT)x, (SHORT)y };
        SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), c);
    }

    static void hideCursor() {
        CONSOLE_CURSOR_INFO ci = { 1, FALSE };
        SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &ci);
    }

    static void showCursor() {
        CONSOLE_CURSOR_INFO ci = { 1, TRUE };
        SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &ci);
    }

    static void color(int c) {
        SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), c);
    }

    static void reset() { color(GREY); }

    static void centered(const string& text, int width = 60) {
        int pad = (width - (int)text.size()) / 2;
        if (pad > 0) cout << string(pad, ' ');
        cout << text << "\n";
    }

    static void divider(int width = 60) {
        cout << string(width, '=') << "\n";
    }
};


class TicTacToe {
private:
    char board[3][3];
    char current;
    int  moves;
    bool vsPC;
    int  winsX, winsO, draws;

    void resetBoard() {
        for (int r = 0; r < 3; r++)
            for (int c = 0; c < 3; c++)
                board[r][c] = ' ';
        moves = 0;
    }

    bool validMove(int r, int c) {
        return r >= 0 && r < 3 && c >= 0 && c < 3 && board[r][c] == ' ';
    }

    bool boardFull() { return moves == 9; }

    bool checkWin(char p) {
        for (int i = 0; i < 3; i++) {
            if (board[i][0] == p && board[i][1] == p && board[i][2] == p) return true;
            if (board[0][i] == p && board[1][i] == p && board[2][i] == p) return true;
        }
        if (board[0][0] == p && board[1][1] == p && board[2][2] == p) return true;
        if (board[0][2] == p && board[1][1] == p && board[2][0] == p) return true;
        return false;
    }

    void showBoard() {
        Console::clear();
        Console::color(YELLOW);
        Console::divider(42);
        Console::centered("TIC TAC TOE", 42);
        Console::divider(42);
        Console::reset();

        cout << "\n";
        Console::color(CYAN);
        cout << "       1     2     3\n";
        cout << "     +-----+-----+-----+\n";
        for (int r = 0; r < 3; r++) {
            cout << "  " << (r + 1) << "  |";
            for (int c = 0; c < 3; c++) {
                char ch = board[r][c];
                cout << "  ";
                if      (ch == 'X') { Console::color(RED);  cout << "X"; }
                else if (ch == 'O') { Console::color(BLUE); cout << "O"; }
                else                { Console::reset();      cout << " "; }
                Console::color(CYAN);
                cout << "  |";
            }
            cout << "\n";
            if (r < 2) cout << "     +-----+-----+-----+\n";
        }
        cout << "     +-----+-----+-----+\n\n";

        Console::color(YELLOW); cout << "  Score  ->  ";
        Console::color(RED);    cout << "X: " << winsX;
        Console::color(GREY);   cout << "  |  ";
        Console::color(BLUE);   cout << "O: " << winsO;
        Console::color(GREY);   cout << "  |  ";
        Console::color(CYAN);   cout << "Draws: " << draws;
        cout << "\n\n";
        Console::reset();
    }

    void pcMove() {
        for (int r = 0; r < 3; r++)
            for (int c = 0; c < 3; c++)
                if (board[r][c] == ' ') {
                    board[r][c] = 'O';
                    if (checkWin('O')) return;
                    board[r][c] = ' ';
                }

        for (int r = 0; r < 3; r++)
            for (int c = 0; c < 3; c++)
                if (board[r][c] == ' ') {
                    board[r][c] = 'X';
                    if (checkWin('X')) { board[r][c] = 'O'; return; }
                    board[r][c] = ' ';
                }

        if (board[1][1] == ' ') { board[1][1] = 'O'; return; }

        int corners[4][2] = { {0,0},{0,2},{2,0},{2,2} };
        for (auto& cr : corners)
            if (board[cr[0]][cr[1]] == ' ') { board[cr[0]][cr[1]] = 'O'; return; }

        for (int r = 0; r < 3; r++)
            for (int c = 0; c < 3; c++)
                if (board[r][c] == ' ') { board[r][c] = 'O'; return; }
    }

    void pickMode() {
        Console::clear();
        Console::color(YELLOW);
        Console::divider(44);
        Console::centered("TIC TAC TOE  -  CHOOSE MODE", 44);
        Console::divider(44);
        Console::reset();
        cout << "\n";
        Console::color(CYAN);
        cout << "    [1]  Player vs Player\n\n";
        cout << "    [2]  Player vs Computer\n\n";
        Console::color(YELLOW);
        Console::divider(44);
        Console::reset();
        cout << "\n  Your choice: ";

        char ch;
        do { ch = _getch(); } while (ch != '1' && ch != '2');
        cout << ch << "\n";
        vsPC = (ch == '2');
    }

    void announceResult(char winner) {
        showBoard();
        if (winner == 'X') {
            Console::color(RED);
            cout << "  Player X wins! Nice one.\n";
            winsX++;
        } else if (winner == 'O') {
            Console::color(BLUE);
            cout << (vsPC ? "  Computer wins this round!" : "  Player O wins! Well played.") << "\n";
            winsO++;
        } else {
            Console::color(CYAN);
            cout << "  It's a draw! Close game.\n";
            draws++;
        }
        Console::reset();
        cout << "\n";
    }

public:
    TicTacToe() : current('X'), moves(0), vsPC(false), winsX(0), winsO(0), draws(0) {}

    void play() {
        pickMode();
        char again = 'y';

        while (again == 'y' || again == 'Y') {
            resetBoard();
            current = 'X';
            bool done = false;

            while (!done) {
                showBoard();

                if (vsPC && current == 'O') {
                    Console::color(ORANGE);
                    cout << "  Computer is thinking";
                    Console::reset();
                    for (int i = 0; i < 3; i++) { Sleep(250); cout << "."; }
                    cout << "\n";
                    pcMove();
                    moves++;
                } else {
                    int row, col;
                    Console::color(current == 'X' ? RED : BLUE);
                    cout << "  Player " << current << "'s turn\n";
                    Console::reset();

                    cout << "  Row (1-3): ";
                    while (!(cin >> row) || row < 1 || row > 3) {
                        cin.clear(); cin.ignore(1000, '\n');
                        cout << "  Try again, Row (1-3): ";
                    }
                    cout << "  Col (1-3): ";
                    while (!(cin >> col) || col < 1 || col > 3) {
                        cin.clear(); cin.ignore(1000, '\n');
                        cout << "  Try again, Col (1-3): ";
                    }

                    row--; col--;
                    if (!validMove(row, col)) {
                        Console::color(RED);
                        cout << "  That spot is taken. Press any key...\n";
                        Console::reset();
                        _getch();
                        continue;
                    }
                    board[row][col] = current;
                    moves++;
                }

                if (checkWin(current)) {
                    announceResult(current);
                    done = true;
                } else if (boardFull()) {
                    announceResult(' ');
                    done = true;
                } else {
                    current = (current == 'X') ? 'O' : 'X';
                }
            }

            cout << "  Play again? (Y/N): ";
            cin >> again;
        }
    }
};


const int S_W = 40;
const int S_H = 20;

class SnakeGame {
private:
    struct Point { int x, y; };

    vector<Point> snake;
    Point food;
    int   dx, dy;
    int   score, best;
    bool  over;
    char  grid[S_H][S_W];

    void spawnFood() {
        vector<Point> empty;
        for (int y = 0; y < S_H; y++)
            for (int x = 0; x < S_W; x++) {
                bool taken = false;
                for (auto& s : snake)
                    if (s.x == x && s.y == y) { taken = true; break; }
                if (!taken) empty.push_back({x, y});
            }
        if (!empty.empty())
            food = empty[rand() % (int)empty.size()];
    }

    void buildGrid() {
        for (int y = 0; y < S_H; y++)
            for (int x = 0; x < S_W; x++)
                grid[y][x] = ' ';
        for (int i = 1; i < (int)snake.size(); i++)
            grid[snake[i].y][snake[i].x] = 'o';
        if (!snake.empty())
            grid[snake[0].y][snake[0].x] = '@';
        grid[food.y][food.x] = '*';
    }

    void draw() {
        Console::gotoxy(0, 0);
        Console::color(YELLOW);
        cout << "+" << string(S_W, '-') << "+\n";

        for (int y = 0; y < S_H; y++) {
            Console::color(YELLOW);
            cout << "|";
            for (int x = 0; x < S_W; x++) {
                char ch = grid[y][x];
                if      (ch == '@') { Console::color(GREEN); cout << "@"; }
                else if (ch == 'o') { Console::color(DKGRN); cout << "o"; }
                else if (ch == '*') { Console::color(RED);   cout << "*"; }
                else                { Console::reset();       cout << " "; }
            }
            Console::color(YELLOW);
            cout << "|\n";
        }

        cout << "+" << string(S_W, '-') << "+\n";
        Console::color(CYAN);
        cout << " Score:" << setw(5) << score
             << "  |  Best:" << setw(5) << best
             << "  |  Length:" << setw(4) << (int)snake.size()
             << "  |  WASD / Arrows = move   Q = quit\n";
        Console::reset();
    }

    void init() {
        snake.clear();
        snake.push_back({ S_W/2,     S_H/2 });
        snake.push_back({ S_W/2 - 1, S_H/2 });
        snake.push_back({ S_W/2 - 2, S_H/2 });
        dx = 1; dy = 0;
        score = 0;
        over  = false;
        spawnFood();
    }

public:
    SnakeGame() : dx(1), dy(0), score(0), best(0), over(false) { food = {0, 0}; }

    void play() {
        Console::clear();
        Console::hideCursor();
        srand((unsigned)time(nullptr));

        char again = 'y';
        while (again == 'y' || again == 'Y') {
            init();
            int speed = 120;

            while (!over) {
                if (_kbhit()) {
                    int key = _getch();
                    if (key == 224 || key == 0) {
                        int ext = _getch();
                        if      (ext == 72 && dy !=  1) { dx =  0; dy = -1; }
                        else if (ext == 80 && dy != -1) { dx =  0; dy =  1; }
                        else if (ext == 75 && dx !=  1) { dx = -1; dy =  0; }
                        else if (ext == 77 && dx != -1) { dx =  1; dy =  0; }
                    } else {
                        char ch = (char)tolower(key);
                        if      (ch == 'w' && dy !=  1) { dx =  0; dy = -1; }
                        else if (ch == 's' && dy != -1) { dx =  0; dy =  1; }
                        else if (ch == 'a' && dx !=  1) { dx = -1; dy =  0; }
                        else if (ch == 'd' && dx != -1) { dx =  1; dy =  0; }
                        else if (ch == 'q') { over = true; break; }
                    }
                }

                Point head = { snake[0].x + dx, snake[0].y + dy };

                if (head.x < 0 || head.x >= S_W || head.y < 0 || head.y >= S_H) {
                    over = true; break;
                }

                for (auto& seg : snake) {
                    if (seg.x == head.x && seg.y == head.y) { over = true; break; }
                }
                if (over) break;

                bool ate = (head.x == food.x && head.y == food.y);
                snake.insert(snake.begin(), head);

                if (ate) {
                    score += 10;
                    if (score > best) best = score;
                    if (speed > 50) speed -= 3;
                    spawnFood();
                } else {
                    snake.pop_back();
                }

                buildGrid();
                draw();
                Sleep(speed);
            }

            int mx = S_W / 2 - 9, my = S_H / 2 - 1;
            Console::gotoxy(mx, my);
            Console::color(RED);
            cout << "+====================+";
            Console::gotoxy(mx, my + 1);
            cout << "|    Game Over!      |";
            Console::gotoxy(mx, my + 2);
            cout << "|  Score : " << setw(4) << score << "       |";
            Console::gotoxy(mx, my + 3);
            cout << "|  Best  : " << setw(4) << best  << "       |";
            Console::gotoxy(mx, my + 4);
            cout << "+====================+";
            Console::reset();

            Console::gotoxy(0, S_H + 4);
            Console::showCursor();
            cout << "\n  Play again? (Y/N): ";
            cin >> again;

            if (again == 'y' || again == 'Y') {
                Console::clear();
                Console::hideCursor();
            }
        }

        Console::showCursor();
    }
};


void showMenu() {
    Console::clear();
    cout << "\n";
    Console::color(YELLOW);
    Console::divider(50);
    Console::centered("NOVA  MINI  GAME  ARCADE", 50);
    Console::divider(50);
    cout << "\n";
    Console::color(CYAN);
    Console::centered("Pick a game:", 50);
    cout << "\n";
    Console::reset();

    cout << "          "; Console::color(RED);   cout << "[1]"; Console::reset(); cout << "  Tic Tac Toe\n\n";
    cout << "          "; Console::color(GREEN); cout << "[2]"; Console::reset(); cout << "  Snake\n\n";
    cout << "          "; Console::color(GREY);  cout << "[3]"; Console::reset(); cout << "  Exit\n\n";

    Console::color(YELLOW);
    Console::divider(50);
    Console::reset();
    cout << "\n  Your choice: ";
}

int main() {
    srand((unsigned)time(nullptr));

    while (true) {
        showMenu();
        char choice = _getch();
        cout << choice << "\n";

        if (choice == '1') {
            TicTacToe ttt;
            ttt.play();
        } else if (choice == '2') {
            SnakeGame snake;
            snake.play();
        } else if (choice == '3') {
            Console::clear();
            Console::color(YELLOW);
            cout << "\n  Thanks for playing! See you next time.\n\n";
            Console::reset();
            break;
        }
    }

    return 0;
}
