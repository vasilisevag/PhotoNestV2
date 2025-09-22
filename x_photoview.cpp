#include "x_photoview.h"
#include "x_photodelegate.h"
#include "x_eventloop.h"
#include <QCoreApplication>
#include <exiv2/exiv2.hpp>
#include <QDir>
#include <QProcess>
#include <unordered_set>
#include <QImageReader>
#include <QPixmapCache>
#include <QPainter>
#include <QDragEnterEvent>
#include <QMimeData>

X_PhotoView::X_PhotoView(QWidget *parent) : QListView(parent), m_photoModel(this), m_photoProxyModel(this, this)
{
    setViewMode(QListView::IconMode);
    setResizeMode(QListView::Adjust);
    setWrapping(true);
    setSpacing(0);
    setItemDelegate(new X_PhotoDelegate(this, this));
    m_photoProxyModel.setSourceModel(&m_photoModel);
    m_photoProxyModel.setDynamicSortFilter(false);
    setModel(&m_photoProxyModel);

    m_thumbPlaceHolder = makePlaceholder();
    setLookAndFeel();
}

void X_PhotoView::setLookAndFeel()
{
    setStyleSheet(
        "QListView {"
        "   background: transparent;"
        "   border: none;"
        "   outline: none;"
        "}"
        "QScrollBar:vertical {"
        "    background: #F0F0F0;"
        "    width: 10px;"
        "    margin: 0;"
        "    border-radius: 5px;"
        "}"
        "QScrollBar::handle:vertical {"
        "    background: #D3D3D3;"
        "    min-height: 20px;"
        "    border-radius: 5px;"
        "}"
        "QScrollBar::handle:vertical:hover {"
        "    background: #C0C0C0;"
        "}"
        "QScrollBar::groove:vertical {"
        "    background: #0000ff;"
        "    border-radius: 4px;"
        "}"
        "QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical,"
        "QScrollBar::add-page:vertical, QScrollBar::sub-page:vertical {"
        "    background: none;"
        "    border: none;"
        "    height: 0;"
        "    width: 0;"
        "}"
    );
}

QPixmap X_PhotoView::makePlaceholder()
{
    int size = 120;
    QPixmap pix(size, size);
    pix.fill(Qt::transparent);
    QPainter p(&pix);
    p.setRenderHint(QPainter::Antialiasing);
    QRectF rect(0, 0, size, size);
    p.setBrush(QColor(211, 211, 211));
    p.setPen(Qt::NoPen);
    p.drawRect(rect);

    return pix;
}

X_Task<QPixmap> X_PhotoView::photoThumb(const QString& path)
{
    X_Task<QPixmap> task = X_Task<QPixmap>::make();

    auto function = [path, task]() mutable {
        QPixmap thumb;
        if (!QPixmapCache::find(path, &thumb)) {
            QImageReader reader(path);
            reader.setAutoTransform(true);
            reader.setScaledSize(QSize(128, 128));
            QImage img = reader.read();
            if (!img.isNull()) {
                thumb = QPixmap::fromImage(img);
                QPixmapCache::insert(path, thumb);
            }
        }

        task.setValue(thumb);
    };

    X_EventLoop::post(function);

    return task;
}

void X_PhotoView::openImagesFolder(const QString& imagesFolder)
{
    QDir dir(imagesFolder);
    QStringList nameFilters;
    nameFilters << "*.jpg" << "*.jpeg" <<  "*.png" << "*.JPG" << "*.JPEG" << "*.PNG";
    QFileInfoList fileList = dir.entryInfoList(nameFilters, QDir::Files);

    for (const QFileInfo &fileInfo : fileList) {

        QString filePath = fileInfo.absoluteFilePath();
        try {
            Exiv2::Image::UniquePtr image = Exiv2::ImageFactory::open(filePath.toStdString());
            image->readMetadata();
            Exiv2::ExifData &exifData = image->exifData();

            auto getExif = [&](const char* key) -> QString {
                Exiv2::ExifKey exifKey(key);
                auto it = exifData.findKey(exifKey);
                return (it != exifData.end()) ? QString::fromStdString(it->toString()) : "N/A";
            };

            QString cameraMake = getExif("Exif.Image.Make");
            QString cameraModel = getExif("Exif.Image.Model");
            QString iso = getExif("Exif.Photo.ISOSpeedRatings");
            QString width = getExif("Exif.Photo.PixelXDimension");
            QString height = getExif("Exif.Photo.PixelYDimension");
            QString latitude = getExif("Exif.GPSInfo.GPSLatitude");
            QString latitudeRef = getExif("Exif.GPSInfo.GPSLatitudeRef");
            QString longitude = getExif("Exif.GPSInfo.GPSLongitude");
            QString longitudeRef = getExif("Exif.GPSInfo.GPSLongitudeRef");
            QString dateTimeOriginal = getExif("Exif.Photo.DateTimeOriginal");
            QString lensMake = getExif("Exif.Photo.LensMake");
            QString lensModel = getExif("Exif.Photo.LensModel");
            QString altitude = getExif("Exif.GPSInfo.GPSAltitude");
            QString gpsTimestamp = getExif("Exif.GPSInfo.GPSTimeStamp");

            QStandardItem* imageItem = new QStandardItem;
            photoThumb(filePath).thenOnMainThread([imageItem](const QPixmap& thumb){
                if (!thumb.isNull()) {
                    imageItem->setData(thumb, Qt::DecorationRole);
                }
            });

            imageItem->setData(m_thumbPlaceHolder, Qt::DecorationRole);
            imageItem->setData(cameraMake + " : " + cameraModel, MetaData::CameraRole);
            imageItem->setData(dateTimeOriginal, MetaData::DateRole);
            imageItem->setData(iso, MetaData::IsoRole);
            imageItem->setData(width + "x" + height, MetaData::ResolutionRole);

            if (latitude != "N/A" && longitude != "N/A") {
                imageItem->setData(latitudeRef + latitude + "," + longitudeRef + longitude + "," + altitude + "," + gpsTimestamp, MetaData::LocationRole);
            } else {
                imageItem->setData(0, MetaData::LocationRole);
            }

            if (!lensMake.isEmpty() && !lensModel.isEmpty()) {
                imageItem->setData(lensMake + " : " + lensModel, MetaData::LensRole);
            } else {
                imageItem->setData(0, MetaData::LensRole);
            }

            m_photoModel.appendRow(imageItem);

        } catch (const Exiv2::Error &e) {

        }

        QCoreApplication::processEvents();
    }
}

MetaData X_PhotoView::metaDataGroupBy()
{
    return m_metaDataGroupBy;
}

void X_PhotoView::sort(MetaData metaData)
{
    m_metaDataGroupBy = metaData;

    for (int row = m_photoModel.rowCount() - 1; row >= 0; --row) {
        QStandardItem *item = m_photoModel.item(row, 0);
        if(item->data(ItemRole).toInt() == Item::Header)
            m_photoModel.removeRow(row);
        else
            break;
    }

    std::unordered_set<QString> set;
    for (int row = 0; row < m_photoModel.rowCount(); ++row) {
        QStandardItem *item = m_photoModel.item(row, 0);
        set.insert(item->data(metaData).toString());
    }

    for (const QString& metaDataString : set) {
        QStandardItem* headerItem = new QStandardItem(metaDataString);
        headerItem->setData(Item::Header, ItemRole);
        m_photoModel.appendRow(headerItem);
    }

    m_photoProxyModel.invalidate();
    m_photoProxyModel.sort(0);
}

void X_PhotoView::dragEnterEvent(QDragEnterEvent* event) {
    if (event->mimeData()->hasUrls())
        event->acceptProposedAction();
    else
        event->ignore();
}

void X_PhotoView::dragMoveEvent(QDragMoveEvent* event) {
    if (event->mimeData()->hasUrls())
        event->acceptProposedAction();
    else
        event->ignore();
}

void X_PhotoView::dropEvent(QDropEvent* event) {
    const QMimeData* mimeData = event->mimeData();

    if (mimeData->hasUrls()) {
        QUrl url = mimeData->urls().first();
        QString path = url.toLocalFile();
        QFileInfo fileInfo(path);
        if (fileInfo.isDir())
            openImagesFolder(path);
    }

    event->acceptProposedAction();
}
