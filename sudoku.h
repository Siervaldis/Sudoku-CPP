// Aizsardzība pret atkārtotu galvenes faila iekļaušanu.
// Avots: https://www.learncpp.com/cpp-tutorial/header-guards/

#ifndef SUDOKU_H
#define SUDOKU_H

class Sudoku {
private:
    int board[9][9];
    bool fixed[9][9];
    int mistakes;

public:
    Sudoku();
    int getNumber(int row, int column);
    void setNumber(int row, int column, int number);
    bool checkRow(int row, int number);
    bool checkColumn(int column, int number);
    bool checkBox(int row, int column, int number);
    bool isValidMove(int row, int column, int number);
    void loadPuzzle();
    bool isComplete();
    bool isFixed(int row, int column);
    int getMistakes();
    void addMistake();
    void resetMistakes();
    void clearNumber(int row, int column);
};

#endif