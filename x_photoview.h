#ifndef X_PHOTOVIEW_H
#define X_PHOTOVIEW_H

#include <QListView>
#include <QWidget>
#include "x_photomodel.h"
#include "x_details.h"
#include "x_photoproxymodel.h"
#include "x_task.h"

class X_PhotoView : public QListView {
    Q_OBJECT

public:
    X_PhotoView(QWidget* parent = nullptr);
    void openImagesFolder(const QString& imagesFolder);
    void sort(MetaData metaData);
    MetaData metaDataGroupBy();

protected:
    void dragEnterEvent(QDragEnterEvent* event) override;
    void dragMoveEvent(QDragMoveEvent* event) override;
    void dropEvent(QDropEvent* event) override;

private:
    void setLookAndFeel();
    X_Task<QPixmap> photoThumb(const QString& path);
    QPixmap makePlaceholder();

    X_PhotoModel m_photoModel;
    X_PhotoProxyModel m_photoProxyModel;
    MetaData m_metaDataGroupBy;
    QPixmap m_thumbPlaceHolder;
};

#endif // X_PHOTOview->_H
