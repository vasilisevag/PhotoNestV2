#include "x_mainwindow.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    X_MainWindow w;
    w.show();
    return a.exec();
}
