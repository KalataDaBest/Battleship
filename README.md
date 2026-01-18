# Battleship Console Game (C++)

This is a console based implementation of the classic Battleship game, developed in C++ as a course project for the Introduction to Programming course at the Faculty of Mathematics and Informatics, Sofia University.

The game is played between a human player and the computer on a square board. The player can choose the board size, ship placement method, and can save or load the game during play.

# Course Information

Course: Introduction to Programming
Faculty: Faculty of Mathematics and Informatics, Sofia University
Semester: Winter Semester 2025/2026
Course Project: Number 5
Author: Kalin Stanev
Faculty Number: 6MI0600599
Compiler: Microsoft Visual C++

# Game Features

* Player versus Computer gameplay
* Three difficulty levels with different board sizes

  * Calm Waters: 10x10 board
  * Rough Seas: 12x12 board
  * Storm of Steel: 15x15 board
* Manual or automatic ship placement
* Ships with lengths from 1 to 4 cells
* Turn based shooting system
* Hit, miss, and sunk ship detection
* Extra turn on successful hit
* Save and load game functionality
* Text based board visualization
* Input validation and error handling

# Board Symbols

~  Water

# Ship

X  Hit
o  Miss
|  Divider between boards

# Saving the Game

The game can be saved during the player turn by entering:

s

The game state is saved in a file named:

battleship_save.txt

The save file contains:

* Board size
* Current turn
* Remaining ship cells for both players
* Full state of all game boards

# Controls

To shoot, enter the row and column separated by a space.

Example:
3 5

To save the game:
s

To quit the current game:
q

# Compilation and Execution

Requirements:

* Windows operating system
* C++ compiler (Microsoft Visual C++ recommended)

Compile using MSVC:
cl battleship.cpp

Run:
battleship.exe

# Project Structure

Battleship/

* battleship.cpp
* battleship_save.txt (created when saving)
* README.md

# Additional Notes

* The game uses system("cls"), which makes it Windows specific
* The computer opponent uses random shooting logic
* The program follows procedural programming principles
* No external libraries are required
