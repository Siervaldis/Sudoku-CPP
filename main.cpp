#include <QApplication>
#include <QMainWindow>

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    QMainWindow window;
    window.setWindowTitle("Sudoku");
    window.resize(600, 700);
    window.show();

    return app.exec();
}