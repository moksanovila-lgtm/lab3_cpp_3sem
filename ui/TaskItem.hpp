#pragma once

#include <QGraphicsItem>
#include <QString>
#include <QColor>

enum class TaskStatus {
    Available,
    Blocked,
    Completed
};

class TaskItem : public QGraphicsItem {
private:
    int index;
    QString name;

    TaskStatus status;

    bool minimal;
    bool maximal;

    QColor GetStatusColor() const;
    QString GetStatusText() const;

public:
    static constexpr qreal Width = 220;
    static constexpr qreal Height = 100;

    TaskItem(
        int index,
        const QString& name,
        TaskStatus status,
        bool minimal,
        bool maximal,
        QGraphicsItem* parent = nullptr
    );

    int GetIndex() const;

    QRectF boundingRect() const override;

    void paint(
        QPainter* painter,
        const QStyleOptionGraphicsItem* option,
        QWidget* widget = nullptr
    ) override;
};