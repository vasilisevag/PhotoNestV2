#ifndef X_PHOTODELEGATE_H
#define X_PHOTODELEGATE_H

#include <QObject>
#include <QStyledItemDelegate>

class X_PhotoView;

class X_PhotoDelegate : public QStyledItemDelegate {
    Q_OBJECT

    static constexpr int ItemRole = Qt::UserRole + 1;

public:
    X_PhotoDelegate(X_PhotoView* photoView, QObject* parent = nullptr);
    void paint(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const override;
    QSize sizeHint(const QStyleOptionViewItem &option, const QModelIndex &index) const override;
    bool editorEvent(QEvent *event, QAbstractItemModel *model, const QStyleOptionViewItem &option, const QModelIndex &index) override;

private:
    X_PhotoView* mp_photoView;
};

#endif // X_PHOTODELEGATE_H
