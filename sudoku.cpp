#include "sudoku.h"

Sudoku::Sudoku() {
    mistakes = 0;
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            board[i][j] = 0;
            fixed[i][j] = false;
        }
    }
}
// Atgriež norādītās spēles laukuma šūnas vērtību.
int Sudoku::getNumber(int row, int column) {
    return board[row][column];
}
// Ievieto skaitli noraditajā spēles lauikuma šūnā
void Sudoku::setNumber(int row, int column, int number) {
    if (isFixed(row, column)==0) {
        board[row][column] = number;
    }

}
//pārbauda vai rindā nav jau ievietots tāds skaitlis
bool Sudoku::checkRow(int row, int number) {
    for (int i = 0; i < 9; i++) {
        if (board[row][i] == number) {
            return false;
        }
    }
    return true;
}
bool Sudoku::checkColumn(int column, int number) {
    for (int i = 0; i < 9; i++) {
        if (board[i][column] == number) {
            return false;
        }
    }
    return true;
}
//pārbauda vai skaitli drīkst ievietot 3x3 blokā (AI help)
bool Sudoku::checkBox(int row, int column, int number) {
    int startRow = (row / 3) * 3;
    int startColumn = (column / 3) * 3;
    for (int i = startRow; i < startRow + 3; i++) {
        for (int j = startColumn; j < startColumn + 3; j++) {
            if (board[i][j] == number) {
                return false;
            }
        }
    }
    return true;
}
//pārbauda vai gājiens atbild spēlēs noteikumiem (visas parbaudes kopā)
bool Sudoku::isValidMove(int row, int column, int number) {

    // Pārbauda, vai skaitlis ir atļautajā diapazonā.
    if (number < 1 || number > 9) {
        return false;
    }

    if (isFixed(row, column)==1) {
        return false;
    }
    if (getNumber(row, column) == number) {
        return true;
    }
    if (checkRow(row, number) &&
        checkColumn(column, number) &&
        checkBox(row, column, number)) {
        return true;
    }
    return false;
}
// Ielādē iepriekš sagatavotu Sudoku spēles laukumu (AI generated).
void Sudoku::loadPuzzle() {
    resetMistakes();

    int puzzle[9][9] = {
        {5, 3, 0, 0, 7, 0, 0, 0, 0},
        {6, 0, 0, 1, 9, 5, 0, 0, 0},
        {0, 9, 8, 0, 0, 0, 0, 6, 0},
        {8, 0, 0, 0, 6, 0, 0, 0, 3},
        {4, 0, 0, 8, 0, 3, 0, 0, 1},
        {7, 0, 0, 0, 2, 0, 0, 0, 6},
        {0, 6, 0, 0, 0, 0, 2, 8, 0},
        {0, 0, 0, 4, 1, 9, 0, 0, 5},
        {0, 0, 0, 0, 8, 0, 0, 7, 9}
    };
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            board[i][j] = puzzle[i][j];

            // Atzīmē sākotnēji dotos skaitļus kā aizsargātus.
            if (puzzle[i][j] != 0) {
                fixed[i][j] = true;
            }
            else {
                fixed[i][j] = false;
            }
        }
    }
}
//Pārbauda vai spēles laukums ir aizpildīts
bool Sudoku::isComplete() {
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            if (board[i][j] == 0) {
                return false;
            }
        }
    }
    return true;
}
// Pārbauda, vai šūna ir aizsargāta.
bool Sudoku::isFixed(int row, int column) {
    return fixed[row][column];
}
// Atgriež spēlētāja kļūdu skaitu.
int Sudoku::getMistakes() {
    return mistakes;
}

// Palielina kļūdu skaitu par vienu.
void Sudoku::addMistake() {
    mistakes++;
}

// Atiestata kļūdu skaitītāju.
void Sudoku::resetMistakes() {
    mistakes = 0;
}
void Sudoku::clearNumber(int row, int column) {
    if (isFixed(row, column)==0) {
        board[row][column] = 0;
    }
}