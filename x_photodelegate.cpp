#include "x_photodelegate.h"
#include "x_photoview.h"
#include <QPainter>
#include <QPainterPath>
#include <QEvent>

X_PhotoDelegate::X_PhotoDelegate(X_PhotoView* photoView, QObject* parent) : QStyledItemDelegate(parent), mp_photoView(photoView)
{

}

void X_PhotoDelegate::paint(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    bool isHeader = index.data(Qt::UserRole + 1).toString() == "header";

    if (isHeader) {
        QRect fullRect(0, option.rect.top(), mp_photoView->viewport()->width(), option.rect.height());
        painter->fillRect(fullRect, QColor("#f0f0f0")); // optional background

        // Draw the header text
        QString text = index.data(Qt::DisplayRole).toString();
        QFont font = option.font;
        font.setBold(true);
        painter->setFont(font);
        painter->setPen(Qt::black);

        QFontMetrics fm(font);
        int textWidth = fm.horizontalAdvance(text);
        int lineY = fullRect.center().y();

        int margin = 10; // space between line and text
        int lineLength = (fullRect.width() - textWidth - margin * 2);
        int leftLineLenght = 20;
        int rightLineLength = lineLength - leftLineLenght;


        painter->drawLine(margin, lineY, margin + leftLineLenght, lineY);
        painter->drawLine(margin + leftLineLenght + textWidth + margin, lineY, fullRect.width() - margin, lineY);

        // Draw text
        painter->drawText(QRect(margin + leftLineLenght, fullRect.top(), textWidth, fullRect.height()), Qt::AlignCenter | Qt::AlignVCenter, text);
    } else {
        painter->setRenderHint(QPainter::Antialiasing);
        QPixmap pix = index.data(Qt::DecorationRole).value<QPixmap>();
        QRect target = option.rect.adjusted(5, 5, -5, -5);

        // Rounded corners path (optional)
        QPainterPath path;
        int radius = 10;
        path.addRoundedRect(target, radius, radius);
        painter->setClipPath(path);

        // Draw the image
        painter->drawPixmap(target, pix.scaled(target.size(), Qt::KeepAspectRatio, Qt::SmoothTransformation));

        painter->setClipping(false); // reset clipping for stroke

        // Draw stroke
        QPen pen(Qt::black);
        pen.setWidth(2);
        painter->setPen(pen);
        painter->drawRoundedRect(target, radius, radius);
    }
}

QSize X_PhotoDelegate::sizeHint(const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    bool isHeader = index.data(Qt::UserRole + 1).toString() == "header";
    if (isHeader)
        return QSize(mp_photoView->viewport()->width(), 40); // full-width header
    return QSize(120, 120); // grid thumbnail size
}

bool X_PhotoDelegate::editorEvent(QEvent *event, QAbstractItemModel *model, const QStyleOptionViewItem &option, const QModelIndex &index)
{
    // if (event->type() == QEvent::MouseButtonRelease) {
    //     bool isHeader = index.data(Qt::UserRole + 1).toString() == "header";
    //     if (isHeader) {
    //         toggleSection(index.row());
    //         return true;
    //     }
    // }

    return QStyledItemDelegate::editorEvent(event, model, option, index);
}
