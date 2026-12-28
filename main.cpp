#include <QApplication>
#include <QMainWindow>
#include <QTableWidget>
#include "sudoku.h"
#include <QHeaderView>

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

    // Paslēpj tabulas rindu un kolonnu virsrakstus.
    // Avots: https://doc.qt.io/qt-6/qheaderview.html
    table->horizontalHeader()->hide();
    table->verticalHeader()->hide();

    // Iestata spēles laukuma šūnu izmērus.
    for (int i = 0; i < 9; i++) {
        table->setRowHeight(i, 20);
        table->setColumnWidth(i, 20);
    }


    // Pārnes Sudoku spēles laukuma vērtības uz grafisko tabulu.
    // Avots: https://doc.qt.io/qt-6/qtablewidget.html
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