#include "TaskItem.hpp"

#include <QPainter>
#include <QPainterPath>
#include <QFontMetrics>
#include <QCursor>

TaskItem::TaskItem(
    int index,
    const QString& name,
    TaskStatus status,
    bool minimal,
    bool maximal,
    QGraphicsItem* parent
)
    : QGraphicsItem(parent),
      index(index),
      name(name),
      status(status),
      minimal(minimal),
      maximal(maximal) {

    setFlag(QGraphicsItem::ItemIsSelectable);

    setCursor(Qt::PointingHandCursor);
    setToolTip(name);
    setZValue(1);
}

int TaskItem::GetIndex() const {
    return index;
}

QRectF TaskItem::boundingRect() const {
    return QRectF(
        -3, -3,
        Width + 6,
        Height + 6
    );
}

QColor TaskItem::GetStatusColor() const {
    switch (status) {
        case TaskStatus::Completed:
            return QColor("#16A34A");

        case TaskStatus::Available:
            return QColor("#6366F1");

        case TaskStatus::Blocked:
            return QColor("#64748B");
    }

    return QColor("#64748B");
}

QString TaskItem::GetStatusText() const {
    switch (status) {
        case TaskStatus::Completed:
            return QStringLiteral("Выполнено");

        case TaskStatus::Available:
            return QStringLiteral("Доступно");

        case TaskStatus::Blocked:
            return QStringLiteral("Заблокировано");
    }

    return {};
}

void TaskItem::paint(
    QPainter* painter,
    const QStyleOptionGraphicsItem*,
    QWidget*
) {
    painter->save();

    painter->setRenderHint(
        QPainter::Antialiasing
    );

    QColor statusColor = GetStatusColor();

    QRectF rect(0, 0, Width, Height);

    QColor borderColor = isSelected()
        ? QColor("#6366F1")
        : QColor("#CBD5E1");

    painter->setPen(
        QPen(borderColor, isSelected() ? 2.5 : 1.0)
    );

    painter->setBrush(Qt::white);

    painter->drawRoundedRect(rect, 10, 10);

    painter->save();

    QPainterPath clip;
    clip.addRoundedRect(rect, 10, 10);

    painter->setClipPath(clip);
    painter->setPen(Qt::NoPen);
    painter->setBrush(statusColor);

    painter->drawRect(
        QRectF(0, 0, 5, Height)
    );

    painter->restore();


    QString type;

    if (minimal && maximal)
        type = QStringLiteral("Независимая");
    else if (minimal)
        type = QStringLiteral("Стартовая");
    else if (maximal)
        type = QStringLiteral("Финальная");
    else
        type = QStringLiteral("Промежуточная");

    painter->setFont(QFont("Sans Serif", 9));
    painter->setPen(QColor("#64748B"));

    painter->drawText(
        QRectF(15, 10, Width - 30, 18),
        Qt::AlignLeft | Qt::AlignVCenter,
        type
    );


    QFont titleFont("Sans Serif", 11);
    titleFont.setBold(true);

    painter->setFont(titleFont);
    painter->setPen(QColor("#1E293B"));

    QFontMetrics metrics(titleFont);

    QString shortName = metrics.elidedText(
        name,
        Qt::ElideRight,
        static_cast<int>(Width - 30)
    );

    painter->drawText(
        QRectF(15, 33, Width - 30, 28),
        Qt::AlignLeft | Qt::AlignVCenter,
        shortName
    );


    painter->setPen(Qt::NoPen);
    painter->setBrush(statusColor);

    painter->drawEllipse(
        QPointF(20, 80), 4, 4
    );

    painter->setFont(QFont("Sans Serif", 9));
    painter->setPen(statusColor);

    painter->drawText(
        QRectF(32, 68, Width - 44, 24),
        Qt::AlignLeft | Qt::AlignVCenter,
        GetStatusText()
    );

    painter->restore();
}