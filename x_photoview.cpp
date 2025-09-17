#include "x_photoview.h"
#include "x_photodelegate.h"

X_PhotoView::X_PhotoView(QWidget *parent) : QListView(parent), m_photoModel(this), m_photoProxyModel(this)
{
    setViewMode(QListView::IconMode);
    setResizeMode(QListView::Adjust);
    setWrapping(true);
    setSpacing(10);
    setItemDelegate(new X_PhotoDelegate(this, this));
    m_photoProxyModel.setSourceModel(&m_photoModel);
    setModel(&m_photoProxyModel);

    // prototyping
    QStringList dates = {"2025-09-15", "2025-09-14"};
    for (const QString &date : dates) {
        // Header
        QStandardItem *header = new QStandardItem(date);
        header->setData("header", Qt::UserRole + 1);
        m_photoModel.appendRow(header);

        // Photos
        for (int i = 0; i < 5; ++i) {
            QPixmap pix("C:/Users/Vasilis/Downloads/face.png"); // replace with your image path
            QStandardItem *photo = new QStandardItem;
            photo->setData(pix, Qt::DecorationRole);
            m_photoModel.appendRow(photo);
        }
    }
    // end
}
