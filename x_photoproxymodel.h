#ifndef X_PHOTOPROXYMODEL_H
#define X_PHOTOPROXYMODEL_H

#include <QObject>
#include <QSortFilterProxyModel>

class X_PhotoView;

class X_PhotoProxyModel : public QSortFilterProxyModel {
    Q_OBJECT

public:
    X_PhotoProxyModel(X_PhotoView* photoView, QObject *parent = nullptr);

protected:
    bool lessThan(const QModelIndex &left, const QModelIndex &right) const override;
    //bool filterAcceptsRow(int source_row, const QModelIndex &source_parent) const override;

private:
    X_PhotoView* mp_photoView;
};

#endif // X_PHOTOPROXYMODEL_H
