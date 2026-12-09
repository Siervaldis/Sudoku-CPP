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