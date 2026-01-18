/**
*
* Solution to course project # 5
* Introduction to programming course
* Faculty of Mathematics and Informatics of Sofia University
* Winter semester 2025/2026
*
* @author Kalin Stanev
* @idnumber 6MI0600599* @compiler VC
*
* <code file>
*
*/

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

int showMainMenu() {
    clearScreen();
    cout << "================================" << endl;
    cout << "         BATTLESHIP" << endl;
    cout << "================================" << endl;
    cout << endl;
    cout << "1. New Game" << endl;
    cout << "2. Load Saved Game" << endl;
    cout << "3. Exit" << endl;
    cout << endl;
    cout << "Choice: ";

    int choice;
    cin >> choice;
    return choice;
}

void chooseDifficulty() {
    clearScreen();
    cout << "================================" << endl;
    cout << "     CHOOSE DIFFICULTY" << endl;
    cout << "================================" << endl;
    cout << endl;
    cout << "1. Calm Waters (10x10)" << endl;
    cout << "2. Rough Seas (12x12)" << endl;
    cout << "3. Storm of Steel (15x15)" << endl;
    cout << endl;
    cout << "Choice: ";

    int choice;
    cin >> choice;

    switch (choice) {
    case 1:
        boardSize = 10;
        break;
    case 2:
        boardSize = 12;
        break;
    case 3:
        boardSize = 15;
        break;
    default:
        boardSize = 10;
    }
}

int chooseShipPlacement() {
    clearScreen();
    cout << "================================" << endl;
    cout << "      SHIP PLACEMENT" << endl;
    cout << "================================" << endl;
    cout << endl;
    cout << "1. Manual placement" << endl;
    cout << "2. Automatic placement" << endl;
    cout << endl;
    cout << "Choice: ";

    int choice;
    cin >> choice;
    return choice;
}

void gameLoop() {
    bool gameOver = false;
    char inputLine[100];

    cin.ignore(10000, '\n');

    while (!gameOver) {
        printBoards();

        if (playerTurn) {
            cout << "Enter 's' to save or coordinates (row col): ";

            cin.getline(inputLine, 100);

            if (inputLine[0] == 's' || inputLine[0] == 'S') {
                if (inputLine[1] == '\0' || inputLine[1] == ' ') {
                    saveGame();
                    cout << "Press Enter to continue..." << endl;
                    cin.get();
                    continue;
                }
            }

            if (inputLine[0] == 'q' || inputLine[0] == 'Q') {
                if (inputLine[1] == '\0') {
                    cout << "Quit game? (y/n): ";
                    char answer;
                    cin >> answer;
                    cin.ignore(10000, '\n');
                    if (answer == 'y' || answer == 'Y') {
                        return;
                    }
                    continue;
                }
            }

            int row = 0, col = 0;
            int i = 0;
            bool valid = true;

            while (inputLine[i] == ' ') i++;

            if (inputLine[i] >= '0' && inputLine[i] <= '9') {
                while (inputLine[i] >= '0' && inputLine[i] <= '9') {
                    row = row * 10 + (inputLine[i] - '0');
                    i++;
                }
            }
            else {
                valid = false;
            }

            while (inputLine[i] == ' ') i++;

            if (valid && inputLine[i] >= '0' && inputLine[i] <= '9') {
                while (inputLine[i] >= '0' && inputLine[i] <= '9') {
                    col = col * 10 + (inputLine[i] - '0');
                    i++;
                }
            }
            else {
                valid = false;
            }

            if (!valid) {
                cout << "Invalid input! Enter two numbers (row col) or 's' to save." << endl;
                cout << "Press Enter..." << endl;
                cin.get();
                continue;
            }

            int result = playerShootAction(row, col);

            if (result == 2) {
                printBoards();
                cout << "CONGRATULATIONS! YOU WIN!" << endl;
                gameOver = true;
            }
            else if (result == 0) {
                playerTurn = false;
            }

        }
        else {
            bool continueComputer = computerShoot();

            if (playerShipCells == 0) {
                printBoards();
                cout << "YOU LOSE! COMPUTER WINS!" << endl;
                gameOver = true;
            }
            else if (!continueComputer) {
                playerTurn = true;
            }
        }
    }

    cout << "Press Enter to return to menu..." << endl;
    cin.get();
}

void startNewGame() {
    chooseDifficulty();

    initializeBoard(playerBoard);
    initializeBoard(computerBoard);
    initializeBoard(playerViewBoard);
    initializeBoard(computerViewBoard);

    int placementChoice = chooseShipPlacement();

    if (placementChoice == 1) {
        manualPlaceShips();
    }
    else {
        autoPlaceShips(playerBoard);
    }

    autoPlaceShips(computerBoard);

    playerShipCells = countShipCells();
    computerShipCells = countShipCells();
    playerTurn = true;

    gameLoop();
}

int main() {
    srand(time(0));

    bool running = true;

    while (running) {
        int menuChoice = showMainMenu();

        switch (menuChoice) {
        case 1:
            startNewGame();
            break;
        case 2:
            if (loadGame()) {
                gameLoop();
            }
            else {
                cout << "Press Enter to continue..." << endl;
                cin.ignore();
                cin.get();
            }
            break;
        case 3:
            running = false;
            break;
        default:
            cout << "Invalid choice!" << endl;
        }
    }

    cout << "Thank you for playing!" << endl;
    return 0;
}