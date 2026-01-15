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

int main()
{
    std::cout << "Hello World!\n";
}
