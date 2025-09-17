#ifndef X_MAINWINDOW_H
#define X_MAINWINDOW_H

#include <QMainWindow>

class X_PhotoView;

class X_MainWindow : public QMainWindow {
    Q_OBJECT

public:
    X_MainWindow(QWidget *parent = nullptr);
    ~X_MainWindow();

private:
    X_PhotoView* mp_photoView;
};
#endif // X_MAINWINDOW_H
