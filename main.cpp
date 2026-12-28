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

    // Ievieto tabulu galvenajā logā.
    window.setCentralWidget(table);

    window.show();

    return app.exec();
}