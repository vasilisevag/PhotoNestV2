#include "x_photodelegate.h"
#include "x_photoview.h"
#include <QPainter>
#include <QPainterPath>
#include <QEvent>
#include <QLinearGradient>

X_PhotoDelegate::X_PhotoDelegate(X_PhotoView* photoView, QObject* parent) : QStyledItemDelegate(parent), mp_photoView(photoView)
{

}

void X_PhotoDelegate::paint(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    bool isHeader = index.data(ItemRole).toInt() == Item::Header;

    painter->save();

    if (isHeader) {
        QRect fullRect(0, option.rect.top(), mp_photoView->viewport()->width(), option.rect.height());

        QLinearGradient gradient(fullRect.topLeft(), fullRect.topRight());
        gradient.setColorAt(1, QColor(255, 255, 255));
        gradient.setColorAt(0, QColor(200, 200, 200));
        painter->setBrush(gradient);
        painter->setPen(Qt::NoPen);
        //painter->drawRect(option.rect);

        QString text = index.data(Qt::DisplayRole).toString();
        QFont font = option.font;
        font.setFamily("Poppins");
        font.setPixelSize(15);
        font.setWeight(QFont::Weight(600));
        painter->setPen(QPen(QColor(65, 65, 65), 1));
        QFontMetrics fm(font);
        int textWidth = fm.horizontalAdvance(text);
        int lineY = fullRect.center().y();
        int margin = 10;
        int leftLineLenght = 0;
        painter->setFont(font);
        painter->drawText(QRect(margin + leftLineLenght, fullRect.top(), textWidth, fullRect.height()), Qt::AlignCenter | Qt::AlignVCenter, text);

    } else {
        painter->setRenderHint(QPainter::Antialiasing);
        QPixmap pix = index.data(Qt::DecorationRole).value<QPixmap>();
        QRect target = option.rect.adjusted(3, 3, -3, -3);
        int radius = 10;
        QPainterPath path;
        path.addRoundedRect(target, radius, radius);
        painter->setClipPath(path);
        QPoint topLeftOffset = target.topLeft() + QPoint((target.width() - pix.width()) / 2, (target.height() - pix.height()) / 2);
        painter->drawPixmap(topLeftOffset, pix);
        painter->setClipping(false);
    }

    painter->restore();
}

QSize X_PhotoDelegate::sizeHint(const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    bool isHeader = index.data(ItemRole).toInt() == Item::Header;

    if (isHeader)
        return QSize(mp_photoView->viewport()->width(), 30);
    else
        return {120, 120};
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
