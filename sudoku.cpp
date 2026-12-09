#include "sudoku.h"

Sudoku::Sudoku() {
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            board[i][j] = 0;
        }
    }
}
// Atgriež norādītās spēles laukuma šūnas vērtību.
int Sudoku::getNumber(int row, int column) {
    return board[row][column];
}
// Ievieto skaitli noraditajā spēles lauikuma šūnā
void Sudoku::setNumber(int row, int column, int number) {
    board[row][column] = number;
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