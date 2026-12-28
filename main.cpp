#include <QApplication>
#include <QMainWindow>
#include <QTableWidget>
#include "sudoku.h"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    QMainWindow window;
    window.setWindowTitle("Sudoku");
    window.resize(600, 700);

    // Izveido Sudoku spēles objektu.
    Sudoku sudoku;
    sudoku.loadPuzzle();

    // Izveido spēles laukumu ar 9 rindām un 9 kolonnām.
    // Avots: https://doc.qt.io/qt-6/qtablewidget.html
    QTableWidget *table = new QTableWidget(9, 9);

    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            int number = sudoku.getNumber(i, j);

            if (number != 0) {
                table->setItem(i, j, new QTableWidgetItem(QString::number(number)));
            }
        }
    }

    // Ievieto tabulu galvenajā logā.
    window.setCentralWidget(table);

    window.show();

    return app.exec();
}