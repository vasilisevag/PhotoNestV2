#ifndef X_PHOTOVIEW_H
#define X_PHOTOVIEW_H

#include <QListView>
#include <QWidget>
#include "x_photomodel.h"
#include "x_photoproxymodel.h"

class X_PhotoView : public QListView {
    Q_OBJECT

public:
    X_PhotoView(QWidget* parent = nullptr);

private:
    X_PhotoModel m_photoModel;
    X_PhotoProxyModel m_photoProxyModel;
};

#endif // X_PHOTOview->_H
