#ifndef X_PHOTOPROXYMODEL_H
#define X_PHOTOPROXYMODEL_H

#include <QObject>
#include <QSortFilterProxyModel>

class X_PhotoProxyModel : public QSortFilterProxyModel {
    Q_OBJECT

protected:
    //bool lessThan(const QModelIndex &left, const QModelIndex &right) const override;
    //bool filterAcceptsRow(int source_row, const QModelIndex &source_parent) const override;

public:
    X_PhotoProxyModel(QObject *parent = nullptr);
};

#endif // X_PHOTOPROXYMODEL_H
