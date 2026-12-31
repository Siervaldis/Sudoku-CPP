#include <QApplication>
#include <QMainWindow>
#include <QTableWidget>
#include "sudoku.h"
#include <QHeaderView>
#include <QSignalBlocker>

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


    // Aizpilda grafisko spēles laukumu.
    // Avots: https://doc.qt.io/qt-6/qtablewidgetitem.html
    //AI help
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {

            int number = sudoku.getNumber(i, j);

            QTableWidgetItem *item = new QTableWidgetItem();

            if (number != 0) {
                item->setText(QString::number(number));
            }

            // Aizliedz sākotnēji doto skaitļu rediģēšanu.
            if (sudoku.isFixed(i,j) == 1) {
                item->setFlags(item->flags() & ~Qt::ItemIsEditable);
            }

            table->setItem(i, j, item);
        }
    }


    // Apstrādā spēlētāja veiktās izmaiņas tabulā.
    // Avots: https://doc.qt.io/qt-6/qtablewidget.html
    QObject::connect(table, &QTableWidget::cellChanged,
                     [&](int row, int column) {

        QTableWidgetItem *item = table->item(row, column);

        // Novērš atkārtotu signāla izsaukšanu.
        QSignalBlocker blocker(table);

        if (sudoku.isFixed(row, column)) {
            item->setText(QString::number(sudoku.getNumber(row, column)));
            return;
        }

        // Ja šūna ir tukša, izdzēš skaitli no masīva.
        if (item->text().isEmpty()) {
            sudoku.clearNumber(row, column);
            return;
        }

        // Pārveido ievadīto tekstu par skaitli.
        bool ok;
        int number = item->text().toInt(&ok);

        // Pārbauda gājiena atbilstību Sudoku noteikumiem.
        if (ok && sudoku.isValidMove(row, column, number)) {
            sudoku.setNumber(row,column,number);
            item->setText(QString::number(number));
        }
        else {
            sudoku.addMistake();

            // Atjauno iepriekšējo šūnas vērtību.
            int oldNumber = sudoku.getNumber(row, column);

            if (oldNumber == 0) {
                item->setText("");
            }
            else {
                item->setText(QString::number(oldNumber));
            }
        }
    });

    // Ievieto tabulu galvenajā logā.
    window.setCentralWidget(table);

    window.show();

    return app.exec();
}