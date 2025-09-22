#include "x_photoproxymodel.h"
#include "x_details.h"
#include "x_photoview.h"

X_PhotoProxyModel::X_PhotoProxyModel(X_PhotoView* photoView, QObject *parent) : QSortFilterProxyModel(parent), mp_photoView(photoView)
{

}

bool X_PhotoProxyModel::lessThan(const QModelIndex &left, const QModelIndex &right) const
{
    bool leftIsHeader = left.data(ItemRole).toInt() == Item::Header;
    bool rightIsHeader = right.data(ItemRole).toInt() == Item::Header;

    MetaData metaData = mp_photoView->metaDataGroupBy();

    if(leftIsHeader && rightIsHeader)
        return left.data().toString() < right.data().toString();

    else if(leftIsHeader && !rightIsHeader)
        return left.data().toString() <= right.data(metaData).toString();

    else if(!leftIsHeader && rightIsHeader)
        return left.data(metaData).toString() < right.data().toString();

    else if(!leftIsHeader && !rightIsHeader)
        return left.data(metaData).toString() < right.data(metaData).toString();
}

// bool X_PhotoProxyModel::filterAcceptsRow(int source_row, const QModelIndex &source_parent) const
// {

// }
