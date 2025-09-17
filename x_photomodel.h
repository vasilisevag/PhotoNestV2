#ifndef X_PHOTOMODEL_H
#define X_PHOTOMODEL_H

#include <QObject>
#include <QStandardItemModel>

class X_PhotoModel : public QStandardItemModel {
    Q_OBJECT

public:
    X_PhotoModel(QObject *parent = nullptr);
};

#endif // X_PHOTOMODEL_H
