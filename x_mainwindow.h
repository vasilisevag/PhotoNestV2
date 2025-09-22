#ifndef X_MAINWINDOW_H
#define X_MAINWINDOW_H

#include <QMainWindow>

class X_PhotoView;
class QPushButton;

class X_MainWindow : public QMainWindow {
    Q_OBJECT

public:
    X_MainWindow(QWidget *parent = nullptr);
    ~X_MainWindow();

private:
    void setConnections();
    void setLookAndFeel();

    X_PhotoView* mp_photoView;
    QPushButton* mp_dateButton;
    QPushButton* mp_resolutionButton;
    QPushButton* mp_cameraButton;
    QPushButton* mp_locationButton;
    QPushButton* mp_isoButton;
};
#endif // X_MAINWINDOW_H
