#include <iostream>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <windows.h>

using namespace std;

const char WATER = '~';
const char SHIP = '#';
const char HIT = 'X';
const char MISS = 'o';
const char DIVIDER = '|';
const int MAX_SIZE = 15;

int boardSize = 10;
char playerBoard[MAX_SIZE][MAX_SIZE];
char computerBoard[MAX_SIZE][MAX_SIZE];
char playerViewBoard[MAX_SIZE][MAX_SIZE];
char computerViewBoard[MAX_SIZE][MAX_SIZE];

int shipSizes[] = { 4, 3, 3, 2, 2, 2, 1, 1, 1, 1 };
int numShips = 10;

int playerShipCells = 0;
int computerShipCells = 0;

bool playerTurn = true;

void clearScreen() {
    system("cls");
}

void initializeBoard(char board[MAX_SIZE][MAX_SIZE]) {
    for (int i = 0; i < boardSize; i++) {
        for (int j = 0; j < boardSize; j++) {
            board[i][j] = WATER;
        }
    }
}

bool canPlaceShip(char board[MAX_SIZE][MAX_SIZE], int row, int col, int size, bool horizontal) {
    if (horizontal) {
        if (col + size > boardSize) return false;
        for (int i = 0; i < size; i++) {
            if (board[row][col + i] != WATER) return false;
        }
    }
    else {
        if (row + size > boardSize) return false;
        for (int i = 0; i < size; i++) {
            if (board[row + i][col] != WATER) return false;
        }
    }
    return true;
}

void placeShip(char board[MAX_SIZE][MAX_SIZE], int row, int col, int size, bool horizontal) {
    if (horizontal) {
        for (int i = 0; i < size; i++) {
            board[row][col + i] = SHIP;
        }
    }
    else {
        for (int i = 0; i < size; i++) {
            board[row + i][col] = SHIP;
        }
    }
}

void autoPlaceShips(char board[MAX_SIZE][MAX_SIZE]) {
    for (int i = 0; i < numShips; i++) {
        bool placed = false;
        while (!placed) {
            int row = rand() % boardSize;
            int col = rand() % boardSize;
            bool horizontal = rand() % 2 == 0;

            if (canPlaceShip(board, row, col, shipSizes[i], horizontal)) {
                placeShip(board, row, col, shipSizes[i], horizontal);
                placed = true;
            }
        }
    }
}

void printBoards() {
    clearScreen();

    cout << "       Computer";
    int spacing = boardSize * 3 - 6;
    for (int i = 0; i < spacing; i++) cout << " ";
    cout << "Player" << endl;

    cout << "   ";
    for (int i = 0; i < boardSize; i++) {
        if (i < 10) cout << i << "  ";
        else cout << i << " ";
    }
    cout << "   ";
    for (int i = 0; i < boardSize; i++) {
        if (i < 10) cout << i << "  ";
        else cout << i << " ";
    }
    cout << endl;

    for (int i = 0; i < boardSize; i++) {
        if (i < 10) cout << i << "  ";
        else cout << i << " ";

        for (int j = 0; j < boardSize; j++) {
            cout << playerViewBoard[i][j] << "  ";
        }

        cout << DIVIDER << "  ";

        for (int j = 0; j < boardSize; j++) {
            cout << playerBoard[i][j] << "  ";
        }

        cout << endl;
    }
    cout << endl;
}

void manualPlaceShips() {
    for (int i = 0; i < numShips; i++) {
        bool placed = false;
        while (!placed) {
            printBoards();
            cout << "Place ship with length " << shipSizes[i] << " cells" << endl;
            cout << "Enter row, column and orientation (0=horizontal, 1=vertical): ";

            int row, col, orientation;
            cin >> row >> col >> orientation;

            if (row < 0 || row >= boardSize || col < 0 || col >= boardSize) {
                cout << "Invalid coordinates! Press Enter..." << endl;
                cin.ignore();
                cin.get();
                continue;
            }

            bool horizontal = (orientation == 0);

            if (canPlaceShip(playerBoard, row, col, shipSizes[i], horizontal)) {
                placeShip(playerBoard, row, col, shipSizes[i], horizontal);
                placed = true;
            }
            else {
                cout << "Invalid position! Ship goes out of board or overlaps." << endl;
                cout << "Press Enter to continue..." << endl;
                cin.ignore();
                cin.get();
            }
        }
    }
}

bool isShipSunk(char board[MAX_SIZE][MAX_SIZE], char viewBoard[MAX_SIZE][MAX_SIZE], int hitRow, int hitCol) {
    int startRow = hitRow, startCol = hitCol;
    int endRow = hitRow, endCol = hitCol;

    while (startCol > 0 && (board[hitRow][startCol - 1] == SHIP || viewBoard[hitRow][startCol - 1] == HIT)) {
        startCol--;
    }
    while (endCol < boardSize - 1 && (board[hitRow][endCol + 1] == SHIP || viewBoard[hitRow][endCol + 1] == HIT)) {
        endCol++;
    }

    if (startCol != endCol) {
        for (int c = startCol; c <= endCol; c++) {
            if (board[hitRow][c] == SHIP && viewBoard[hitRow][c] != HIT) {
                return false;
            }
        }
        return true;
    }

    startRow = hitRow;
    endRow = hitRow;
    while (startRow > 0 && (board[startRow - 1][hitCol] == SHIP || viewBoard[startRow - 1][hitCol] == HIT)) {
        startRow--;
    }
    while (endRow < boardSize - 1 && (board[endRow + 1][hitCol] == SHIP || viewBoard[endRow + 1][hitCol] == HIT)) {
        endRow++;
    }

    for (int r = startRow; r <= endRow; r++) {
        if (board[r][hitCol] == SHIP && viewBoard[r][hitCol] != HIT) {
            return false;
        }
    }
    return true;
}

int playerShootAction(int row, int col) {
    if (row < 0 || row >= boardSize || col < 0 || col >= boardSize) {
        cout << "Invalid coordinates!" << endl;
        cout << "Press Enter..." << endl;
        cin.get();
        return -1;
    }

    if (playerViewBoard[row][col] != WATER) {
        cout << "You already shot there!" << endl;
        cout << "Press Enter..." << endl;
        cin.get();
        return -1;
    }

    if (computerBoard[row][col] == SHIP) {
        playerViewBoard[row][col] = HIT;
        computerShipCells--;

        printBoards();

        if (isShipSunk(computerBoard, playerViewBoard, row, col)) {
            cout << "SHIP SUNK!" << endl;
        }
        else {
            cout << "HIT!" << endl;
        }

        if (computerShipCells == 0) {
            return 2;
        }

        cout << "You get another turn!" << endl;
        cout << "Press Enter..." << endl;
        cin.get();
        return 1;
    }
    else {
        playerViewBoard[row][col] = MISS;
        printBoards();
        cout << "MISS!" << endl;
        cout << "Press Enter..." << endl;
        cin.get();
        return 0;
    }
}

bool computerShoot() {
    int row, col;

    do {
        row = rand() % boardSize;
        col = rand() % boardSize;
    } while (computerViewBoard[row][col] != WATER);

    cout << "Computer shoots at: " << row << " " << col << endl;

    if (playerBoard[row][col] == SHIP) {
        computerViewBoard[row][col] = HIT;
        playerBoard[row][col] = HIT;
        playerShipCells--;

        printBoards();

        if (isShipSunk(playerBoard, computerViewBoard, row, col)) {
            cout << "Computer sunk your ship!" << endl;
        }
        else {
            cout << "Computer hit!" << endl;
        }

        if (playerShipCells == 0) {
            return false;
        }

        cout << "Computer gets another turn!" << endl;
        cout << "Press Enter..." << endl;
        cin.get();
        return true;
    }
    else {
        computerViewBoard[row][col] = MISS;
        playerBoard[row][col] = MISS;
        printBoards();
        cout << "Computer missed!" << endl;
        cout << "Press Enter..." << endl;
        cin.get();
        return false;
    }
}

int countShipCells() {
    int total = 0;
    for (int i = 0; i < numShips; i++) {
        total += shipSizes[i];
    }
    return total;
}

void saveGame() {
    ofstream file("battleship_save.txt");
    if (!file) {
        cout << "Error saving game!" << endl;
        return;
    }

    file << boardSize << endl;
    file << playerTurn << endl;
    file << playerShipCells << endl;
    file << computerShipCells << endl;

    // Zapazvane na daskite
    for (int i = 0; i < boardSize; i++) {
        for (int j = 0; j < boardSize; j++) {
            file << playerBoard[i][j];
        }
        file << endl;
    }

    for (int i = 0; i < boardSize; i++) {
        for (int j = 0; j < boardSize; j++) {
            file << computerBoard[i][j];
        }
        file << endl;
    }

    for (int i = 0; i < boardSize; i++) {
        for (int j = 0; j < boardSize; j++) {
            file << playerViewBoard[i][j];
        }
        file << endl;
    }

    for (int i = 0; i < boardSize; i++) {
        for (int j = 0; j < boardSize; j++) {
            file << computerViewBoard[i][j];
        }
        file << endl;
    }

    file.close();
    cout << "Game saved successfully!" << endl;
}

bool loadGame() {
    ifstream file("battleship_save.txt");
    if (!file) {
        cout << "No saved game found!" << endl;
        return false;
    }

    file >> boardSize;
    file >> playerTurn;
    file >> playerShipCells;
    file >> computerShipCells;

    // Zarezhdane na daskite
    for (int i = 0; i < boardSize; i++) {
        for (int j = 0; j < boardSize; j++) {
            file >> playerBoard[i][j];
        }
    }

    for (int i = 0; i < boardSize; i++) {
        for (int j = 0; j < boardSize; j++) {
            file >> computerBoard[i][j];
        }
    }

    for (int i = 0; i < boardSize; i++) {
        for (int j = 0; j < boardSize; j++) {
            file >> playerViewBoard[i][j];
        }
    }

    for (int i = 0; i < boardSize; i++) {
        for (int j = 0; j < boardSize; j++) {
            file >> computerViewBoard[i][j];
        }
    }

    file.close();
    cout << "Game loaded successfully!" << endl;
    return true;
}

int main()
{
    std::cout << "Hello World!\n";
}
