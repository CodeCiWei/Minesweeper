#include "Minesweeper.h"
#include <QtWidgets/QApplication>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    Minesweeper window;
    window.show();
    return app.exec();
}
