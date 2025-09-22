#include "x_mainwindow.h"
#include "x_photoview.h"
#include "x_details.h"
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>

X_MainWindow::X_MainWindow(QWidget *parent) : QMainWindow(parent), mp_photoView(new X_PhotoView(this))
{
    mp_dateButton = new QPushButton(QIcon("date.png"), " Date");
    mp_resolutionButton = new QPushButton(QIcon("resolution.png"), " Resolution");
    mp_cameraButton = new QPushButton(QIcon("camera.png"), " Camera");
    mp_locationButton = new QPushButton(QIcon("location.png"), " Location");
    mp_isoButton = new QPushButton(QIcon("iso.png"), " ISO");

    QWidget* containerWidget = new QWidget(this);
    QVBoxLayout* containerLayout = new QVBoxLayout(containerWidget);
    setCentralWidget(containerWidget);

    QHBoxLayout* buttonsLayout = new QHBoxLayout;
    buttonsLayout->addWidget(mp_dateButton);
    buttonsLayout->addWidget(mp_resolutionButton);
    buttonsLayout->addWidget(mp_cameraButton);
    buttonsLayout->addWidget(mp_locationButton);
    buttonsLayout->addWidget(mp_isoButton);
    buttonsLayout->addStretch();

    containerLayout->addLayout(buttonsLayout);
    containerLayout->addWidget(mp_photoView);

    setConnections();
    setLookAndFeel();
}

X_MainWindow::~X_MainWindow()
{

}

void X_MainWindow::setConnections()
{
    auto callback = [this](MetaData metaData){
        mp_photoView->sort(metaData);
    };

    connect(mp_dateButton, &QPushButton::clicked, this, [callback, this](){
        callback(MetaData::DateRole);
    });

    connect(mp_resolutionButton, &QPushButton::clicked, this, [callback, this](){
        callback(MetaData::ResolutionRole);
    });

    connect(mp_cameraButton, &QPushButton::clicked, this, [callback, this](){
        callback(MetaData::CameraRole);
    });

    connect(mp_locationButton, &QPushButton::clicked, this, [callback, this](){
        callback(MetaData::LocationRole);
    });

    connect(mp_isoButton, &QPushButton::clicked, this, [callback, this](){
        callback(MetaData::IsoRole);
    });
}

void X_MainWindow::setLookAndFeel()
{
    setStyleSheet(
        "X_MainWindow {"
            "background-color: #FFFFFF;"
        "}"
        "QPushButton {"
        "   font-family: Poppins, sans-serif;"
        "   font-size: 15px;"
        "   color: #484848;"
        "   background-color: transparent;"
        "   border: 1px solid #BFBFBF;"
        "   border-radius: 15px;"
        "   padding: 4px 15px;"
        "}"
        "QPushButton:hover {"
        "   background-color: #E3EFFF;"
        "}"
    );
}
