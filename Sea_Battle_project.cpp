#include <iostream>
#include <limits>
#include <vector>
#include <string>
#include <cctype>      // toupper
#include <cstdlib>     // system, rand, srand
#include <ctime>       // time
#include <chrono>      // sleep_for, milliseconds
#include <thread>      // this_thread
#include <functional>  // function

using namespace std;

const int BOARD_SIZE = 10;
const char EMPTY = '.';
const char SHIP = 'k';
const char HIT = 'X';
const char MISS = '0';
const char DESTROYED = '*';  // полностью уничтоженный корабль

// Очистка консоли
void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

// Пауза до нажатия Enter (используется после хода игрока)
void pauseProgram() {
    cout << "Нажмите Enter, чтобы продолжить...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}

// Короткая пауза без ожидания ввода (для бота)
void shortPause() {
    this_thread::sleep_for(chrono::milliseconds(1500));
}

// Меню
void displayMenu() {
    cout << "****************************\n";
    cout << "Игра 'Морской бой' :3\n";
    cout << "****************************\n";
    cout << "1. PvP – ручная расстановка\n";
    cout << "2. PvP – случайная расстановка\n";
    cout << "3. Игрок против бота – ручная расстановка игрока\n";
    cout << "4. Игрок против бота – случайная расстановка у обоих\n";
    cout << "5. Выйти из игры\n";
    cout << "****************************\n";
    cout << "Выберите режим: ";
}

// Ввод числа с защитой
int getUserChoice() {
    int choice;
    while (true) {
        cin >> choice;
        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Ошибка! Введите число от 1 до 5: ";
            continue;
        }
        if (choice >= 1 && choice <= 5) return choice;
        cout << "Ошибка! Введите число от 1 до 5: ";
    }
}

// Отображение поля
void displayGameBoard(const vector<vector<char>>& board) {
    char letters[BOARD_SIZE] = {'A','B','C','D','E','F','G','H','I','J'};
    cout << "    ";
    for (int i = 0; i < BOARD_SIZE; ++i) cout << letters[i] << " ";
    cout << endl;

    for (int row = 0; row < BOARD_SIZE; ++row) {
        if (row + 1 < 10) cout << " " << row + 1 << " ";
        else cout << row + 1 << " ";
        for (int col = 0; col < BOARD_SIZE; ++col)
            cout << board[row][col] << " ";
        cout << endl;
    }
    cout << endl;
}

// Проверка: клетка и все соседние свободны
bool isCellFreeForShip(const vector<vector<char>>& board, int r, int c) {
    if (board[r][c] != EMPTY) return false;
    for (int dr = -1; dr <= 1; ++dr) {
        for (int dc = -1; dc <= 1; ++dc) {
            if (dr == 0 && dc == 0) continue;
            int nr = r + dr, nc = c + dc;
            if (nr >= 0 && nr < BOARD_SIZE && nc >= 0 && nc < BOARD_SIZE) {
                if (board[nr][nc] != EMPTY) return false;
            }
        }
    }
    return true;
}

// Можно ли поставить корабль
bool canPlaceShip(const vector<vector<char>>& board, int row, int col, int size, char dir) {
    if (dir == 'H') {
        if (col + size > BOARD_SIZE) return false;
        for (int i = 0; i < size; ++i)
            if (!isCellFreeForShip(board, row, col + i)) return false;
    } else {
        if (row + size > BOARD_SIZE) return false;
        for (int i = 0; i < size; ++i)
            if (!isCellFreeForShip(board, row + i, col)) return false;
    }
    return true;
}

// Размещение корабля на доске
void placeShipOnBoard(vector<vector<char>>& board, int row, int col, int size, char dir) {
    if (dir == 'H')
        for (int i = 0; i < size; ++i) board[row][col + i] = SHIP;
    else
        for (int i = 0; i < size; ++i) board[row + i][col] = SHIP;
}

// Ручная расстановка
void placeShipsManually(vector<vector<char>>& board, int playerNum) {
    cout << "\n=== ИГРОК " << playerNum << " ===\n";
    cout << "Расставьте корабли по правилам:\n";
    cout << "- 4 однопалубных (1 клетка)\n";
    cout << "- 3 двухпалубных (2 клетки)\n";
    cout << "- 2 трёхпалубных (3 клетки)\n";
    cout << "- 1 четырёхпалубный (4 клетки)\n\n";

    vector<pair<int, int>> shipTypes = {{4,1},{3,2},{2,3},{1,4}};
    string shipNames[] = {"однопалубный","двухпалубный","трёхпалубный","четырёхпалубный"};

    for (size_t i = 0; i < shipTypes.size(); ++i) {
        int count = shipTypes[i].first, size = shipTypes[i].second;
        for (int ship = 0; ship < count; ++ship) {
            bool placed = false;
            while (!placed) {
                cout << "---\nРазместите " << shipNames[i]
                     << " (осталось " << count - ship << "):\n";
                cout << "Формат: БУКВА ЦИФРА НАПРАВЛЕНИЕ (A1 H): ";
                string pos; char dir;
                cin >> pos >> dir;
                if (pos.length() < 2) { cout << "Неверный формат!\n"; continue; }
                int col = toupper(pos[0]) - 'A';
                int row = stoi(pos.substr(1)) - 1;
                dir = toupper(dir);
                if (col < 0 || col >= BOARD_SIZE || row < 0 || row >= BOARD_SIZE) {
                    cout << "Вне поля! Буквы A-J, цифры 1-10.\n"; continue;
                }
                if (dir != 'H' && dir != 'V') {
                    cout << "Направление H или V!\n"; continue;
                }
                if (canPlaceShip(board, row, col, size, dir)) {
                    placeShipOnBoard(board, row, col, size, dir);
                    placed = true;
                    cout << "Корабль размещён!\n";
                    displayGameBoard(board);
                } else {
                    cout << "Нельзя! Проверьте границы и соседние корабли.\n";
                }
            }
        }
    }
    cout << "Все корабли расставлены!\n";
    pauseProgram();
    clearScreen();
}

// Случайная расстановка
void placeShipsRandomly(vector<vector<char>>& board) {
    vector<pair<int, int>> types = {{4,1},{3,2},{2,3},{1,4}};
    for (auto& t : types) {
        for (int i = 0; i < t.first; ++i) {
            bool placed = false;
            while (!placed) {
                int r = rand() % BOARD_SIZE;
                int c = rand() % BOARD_SIZE;
                char d = (rand() % 2) ? 'H' : 'V';
                if (canPlaceShip(board, r, c, t.second, d)) {
                    placeShipOnBoard(board, r, c, t.second, d);
                    placed = true;
                }
            }
        }
    }
}

// Ввод координат выстрела
void getShotCoordinates(int& row, int& col) {
    while (true) {
        cout << "Введите координаты (например B5): ";
        string pos; cin >> pos;
        if (pos.length() < 2) { cout << "Неверный формат!\n"; continue; }
        int c = toupper(pos[0]) - 'A';
        int r = stoi(pos.substr(1)) - 1;
        if (c < 0 || c >= BOARD_SIZE || r < 0 || r >= BOARD_SIZE) {
            cout << "Вне поля! Буквы A-J, цифры 1-10.\n"; continue;
        }
        row = r; col = c;
        return;
    }
}

// Поиск клеток одного корабля (для проверки уничтожения)
void findShipCells(const vector<vector<char>>& board, int r, int c,
                   vector<pair<int,int>>& cells, vector<vector<bool>>& visited) {
    if (r<0||r>=BOARD_SIZE||c<0||c>=BOARD_SIZE) return;
    if (visited[r][c]) return;
    if (board[r][c] != HIT && board[r][c] != SHIP) return;
    visited[r][c] = true;
    cells.push_back({r,c});
    findShipCells(board, r-1, c, cells, visited);
    findShipCells(board, r+1, c, cells, visited);
    findShipCells(board, r, c-1, cells, visited);
    findShipCells(board, r, c+1, cells, visited);
}

// Проверка уничтожения корабля и обводка
void checkAndMarkSunk(vector<vector<char>>& enemyShipBoard,
                      vector<vector<char>>& myShotBoard, int row, int col) {
    vector<pair<int,int>> shipCells;
    vector<vector<bool>> visited(BOARD_SIZE, vector<bool>(BOARD_SIZE, false));
    findShipCells(enemyShipBoard, row, col, shipCells, visited);

    bool allHit = true;
    for (auto& cell : shipCells)
        if (enemyShipBoard[cell.first][cell.second] != HIT) { allHit = false; break; }

    if (allHit) {
        // Замена HIT на DESTROYED ('*')
        for (auto& cell : shipCells)
            enemyShipBoard[cell.first][cell.second] = DESTROYED;
        // Обводка нулями вокруг
        for (auto& cell : shipCells) {
            for (int dr = -1; dr <= 1; ++dr) {
                for (int dc = -1; dc <= 1; ++dc) {
                    int nr = cell.first + dr, nc = cell.second + dc;
                    if (nr>=0 && nr<BOARD_SIZE && nc>=0 && nc<BOARD_SIZE) {
                        if (myShotBoard[nr][nc] == EMPTY)
                            myShotBoard[nr][nc] = MISS;
                    }
                }
            }
        }
        cout << "Корабль уничтожен! (*) и обведён нулями.\n";
    }
}

// Выстрел: возвращает true, если попадание
bool makeShot(vector<vector<char>>& enemyShipBoard, vector<vector<char>>& myShotBoard,
              int row, int col) {
    if (myShotBoard[row][col] == HIT || myShotBoard[row][col] == MISS ||
        myShotBoard[row][col] == DESTROYED) {
        cout << "Вы уже стреляли сюда!\n";
        return false;
    }

    if (enemyShipBoard[row][col] == SHIP) {
        enemyShipBoard[row][col] = HIT;
        myShotBoard[row][col] = HIT;
        cout << "Попадание!\n";
        checkAndMarkSunk(enemyShipBoard, myShotBoard, row, col);
        return true;
    } else {
        myShotBoard[row][col] = MISS;
        cout << "Промах!\n";
        return false;
    }
}

// Все корабли потоплены?
bool allShipsSunk(const vector<vector<char>>& board) {
    for (int r = 0; r < BOARD_SIZE; ++r)
        for (int c = 0; c < BOARD_SIZE; ++c)
            if (board[r][c] == SHIP) return false;
    return true;
}

// ------------------- Режимы ---------------------
void playPvPManual() {
    clearScreen();
    cout << "Режим: PvP с ручной расстановкой\n";
    vector<vector<char>> p1Ships(BOARD_SIZE, vector<char>(BOARD_SIZE, EMPTY));
    vector<vector<char>> p2Ships(BOARD_SIZE, vector<char>(BOARD_SIZE, EMPTY));
    vector<vector<char>> p1Shots(BOARD_SIZE, vector<char>(BOARD_SIZE, EMPTY));
    vector<vector<char>> p2Shots(BOARD_SIZE, vector<char>(BOARD_SIZE, EMPTY));

    cout << "Игрок 1, поле:\n"; displayGameBoard(p1Ships);
    placeShipsManually(p1Ships, 1);
    cout << "Игрок 2, поле:\n"; displayGameBoard(p2Ships);
    placeShipsManually(p2Ships, 2);

    int turn = 1;
    bool over = false;
    while (!over) {
        clearScreen();
        if (turn == 1) {
            cout << "Ход Игрока 1\nВаше поле:\n"; displayGameBoard(p1Ships);
            cout << "Поле противника:\n"; displayGameBoard(p1Shots);
            int r, c;
            while (true) {
                getShotCoordinates(r, c);
                if (p1Shots[r][c] != HIT && p1Shots[r][c] != MISS &&
                    p1Shots[r][c] != DESTROYED) break;
                cout << "Уже стреляли!\n";
            }
            bool hit = makeShot(p2Ships, p1Shots, r, c);
            if (allShipsSunk(p2Ships)) {
                cout << "Игрок 1 победил!\n"; over = true;
            }
            if (!hit) turn = 2;
        } else {
            cout << "Ход Игрока 2\nВаше поле:\n"; displayGameBoard(p2Ships);
            cout << "Поле противника:\n"; displayGameBoard(p2Shots);
            int r, c;
            while (true) {
                getShotCoordinates(r, c);
                if (p2Shots[r][c] != HIT && p2Shots[r][c] != MISS &&
                    p2Shots[r][c] != DESTROYED) break;
                cout << "Уже стреляли!\n";
            }
            bool hit = makeShot(p1Ships, p2Shots, r, c);
            if (allShipsSunk(p1Ships)) {
                cout << "Игрок 2 победил!\n"; over = true;
            }
            if (!hit) turn = 1;
        }
        if (!over) pauseProgram();
    }
    pauseProgram();
}

void playPvPAuto() {
    clearScreen(); cout << "PvP со случайной расстановкой\n";
    vector<vector<char>> p1Ships(BOARD_SIZE, vector<char>(BOARD_SIZE, EMPTY));
    vector<vector<char>> p2Ships(BOARD_SIZE, vector<char>(BOARD_SIZE, EMPTY));
    vector<vector<char>> p1Shots(BOARD_SIZE, vector<char>(BOARD_SIZE, EMPTY));
    vector<vector<char>> p2Shots(BOARD_SIZE, vector<char>(BOARD_SIZE, EMPTY));
    placeShipsRandomly(p1Ships); placeShipsRandomly(p2Ships);
    cout << "Корабли расставлены.\n"; pauseProgram();

    int turn = 1; bool over = false;
    while (!over) {
        clearScreen();
        if (turn == 1) {
            cout << "Ход Игрока 1\nВаше поле:\n"; displayGameBoard(p1Ships);
            cout << "Поле противника:\n"; displayGameBoard(p1Shots);
            int r, c;
            while (true) {
                getShotCoordinates(r, c);
                if (p1Shots[r][c] != HIT && p1Shots[r][c] != MISS &&
                    p1Shots[r][c] != DESTROYED) break;
                cout << "Уже стреляли!\n";
            }
            bool hit = makeShot(p2Ships, p1Shots, r, c);
            if (allShipsSunk(p2Ships)) { cout << "Игрок 1 победил!\n"; over = true; }
            if (!hit) turn = 2;
        } else {
            cout << "Ход Игрока 2\nВаше поле:\n"; displayGameBoard(p2Ships);
            cout << "Поле противника:\n"; displayGameBoard(p2Shots);
            int r, c;
            while (true) {
                getShotCoordinates(r, c);
                if (p2Shots[r][c] != HIT && p2Shots[r][c] != MISS &&
                    p2Shots[r][c] != DESTROYED) break;
                cout << "Уже стреляли!\n";
            }
            bool hit = makeShot(p1Ships, p2Shots, r, c);
            if (allShipsSunk(p1Ships)) { cout << "Игрок 2 победил!\n"; over = true; }
            if (!hit) turn = 1;
        }
        if (!over) pauseProgram();
    }
    pauseProgram();
}

// Ход бота – без ожидания Enter
void botMove(vector<vector<char>>& playerShips, vector<vector<char>>& botShots,
             bool& playerTurn, bool& over, vector<pair<int,int>>& avail,
             function<void()> updateAvail) {
    cout << "Ход бота...\n";
    if (avail.empty()) { cout << "Ошибка: нет клеток!\n"; return; }
    int idx = rand() % avail.size();
    int row = avail[idx].first, col = avail[idx].second;
    avail.erase(avail.begin() + idx);
    cout << "Бот стреляет в " << char('A'+col) << row+1 << "... ";
    bool hit = makeShot(playerShips, botShots, row, col);
    if (allShipsSunk(playerShips)) {
        clearScreen();
        cout << "Бот победил! Все ваши корабли потоплены.\n";
        over = true;
        return;
    }
    if (!hit) {
        playerTurn = true;
        updateAvail();
    }
    cout << endl;
    displayGameBoard(botShots);
    shortPause(); // только пауза, без Enter
}

// Игрок против бота (ручная расстановка игрока)
void playPvBotManual() {
    clearScreen(); cout << "Режим: Игрок против бота (ручная расстановка)\n";
    vector<vector<char>> playerShips(BOARD_SIZE, vector<char>(BOARD_SIZE, EMPTY));
    vector<vector<char>> botShips(BOARD_SIZE, vector<char>(BOARD_SIZE, EMPTY));
    vector<vector<char>> playerShots(BOARD_SIZE, vector<char>(BOARD_SIZE, EMPTY));
    vector<vector<char>> botShots(BOARD_SIZE, vector<char>(BOARD_SIZE, EMPTY));

    displayGameBoard(playerShips);
    placeShipsManually(playerShips, 1);
    placeShipsRandomly(botShips);
    cout << "Бот расставил свои корабли.\n"; pauseProgram();

    bool playerTurn = true, over = false;
    vector<pair<int,int>> avail;
    auto updateAvail = [&]() {
        avail.clear();
        for (int r=0; r<BOARD_SIZE; ++r)
            for (int c=0; c<BOARD_SIZE; ++c)
                if (botShots[r][c] == EMPTY) avail.push_back({r,c});
    };
    updateAvail();

    while (!over) {
        clearScreen();
        if (playerTurn) {
            cout << "Ваш ход\nВаше поле:\n"; displayGameBoard(playerShips);
            cout << "Поле противника (ваши выстрелы):\n"; displayGameBoard(playerShots);
            int r, c;
            while (true) {
                getShotCoordinates(r, c);
                if (playerShots[r][c] != HIT && playerShots[r][c] != MISS &&
                    playerShots[r][c] != DESTROYED) break;
                cout << "Уже стреляли!\n";
            }
            bool hit = makeShot(botShips, playerShots, r, c);
            if (allShipsSunk(botShips)) {
                cout << "Вы победили!\n"; over = true;
            }
            if (!hit) playerTurn = false;
            if (!over) pauseProgram();
        } else {
            botMove(playerShips, botShots, playerTurn, over, avail, updateAvail);
        }
    }
    pauseProgram();
}

// Игрок против бота (случайная расстановка у обоих)
void playPvBotAuto() {
    clearScreen(); cout << "Режим: Игрок против бота (случайная расстановка)\n";
    vector<vector<char>> playerShips(BOARD_SIZE, vector<char>(BOARD_SIZE, EMPTY));
    vector<vector<char>> botShips(BOARD_SIZE, vector<char>(BOARD_SIZE, EMPTY));
    vector<vector<char>> playerShots(BOARD_SIZE, vector<char>(BOARD_SIZE, EMPTY));
    vector<vector<char>> botShots(BOARD_SIZE, vector<char>(BOARD_SIZE, EMPTY));

    placeShipsRandomly(playerShips); placeShipsRandomly(botShips);
    cout << "Корабли расставлены автоматически.\n"; pauseProgram();

    bool playerTurn = true, over = false;
    vector<pair<int,int>> avail;
    auto updateAvail = [&]() {
        avail.clear();
        for (int r=0; r<BOARD_SIZE; ++r)
            for (int c=0; c<BOARD_SIZE; ++c)
                if (botShots[r][c] == EMPTY) avail.push_back({r,c});
    };
    updateAvail();

    while (!over) {
        clearScreen();
        if (playerTurn) {
            cout << "Ваш ход\nВаше поле:\n"; displayGameBoard(playerShips);
            cout << "Поле противника (ваши выстрелы):\n"; displayGameBoard(playerShots);
            int r, c;
            while (true) {
                getShotCoordinates(r, c);
                if (playerShots[r][c] != HIT && playerShots[r][c] != MISS &&
                    playerShots[r][c] != DESTROYED) break;
                cout << "Уже стреляли!\n";
            }
            bool hit = makeShot(botShips, playerShots, r, c);
            if (allShipsSunk(botShips)) {
                cout << "Вы победили!\n"; over = true;
            }
            if (!hit) playerTurn = false;
            if (!over) pauseProgram();
        } else {
            botMove(playerShips, botShots, playerTurn, over, avail, updateAvail);
        }
    }
    pauseProgram();
}

// ------------------- Главное меню -------------------
int main() {
    srand(static_cast<unsigned>(time(nullptr))); // исправлено
    while (true) {
        clearScreen();
        displayMenu();
        int choice = getUserChoice();
        if (choice == 5) {
            cout << "До свидания!\n"; break;
        }
        switch (choice) {
            case 1: playPvPManual(); break;
            case 2: playPvPAuto(); break;
            case 3: playPvBotManual(); break;
            case 4: playPvBotAuto(); break;
        }
    }
    return 0;
}