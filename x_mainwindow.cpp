#include "x_mainwindow.h"
#include "x_photoview.h"

X_MainWindow::X_MainWindow(QWidget *parent) : QMainWindow(parent), mp_photoView(new X_PhotoView(this))
{
    setCentralWidget(mp_photoView);
}

X_MainWindow::~X_MainWindow()
{

}
