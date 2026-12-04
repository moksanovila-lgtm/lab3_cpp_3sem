#include "GraphView.hpp"

#include <QPainter>
#include <QPainterPath>
#include <QGraphicsPathItem>
#include <QGraphicsPolygonItem>
#include <QWheelEvent>
#include <QLineF>

#include <algorithm>
#include <cmath>

GraphView::GraphView(
    QtGraphModel* model,
    QWidget* parent
)
    : QGraphicsView(parent),
      scene(new QGraphicsScene(this)),
      model(model) {

    setScene(scene);

    setRenderHint(QPainter::Antialiasing);
    setRenderHint(QPainter::TextAntialiasing);

    setDragMode(QGraphicsView::ScrollHandDrag);

    setTransformationAnchor(
        QGraphicsView::AnchorUnderMouse
    );

    setResizeAnchor(
        QGraphicsView::AnchorViewCenter
    );

    setFrameShape(QFrame::NoFrame);

    connect(
        model,
        &QtGraphModel::GraphChanged,
        this,
        &GraphView::OnGraphChanged
    );

    connect(
        scene,
        &QGraphicsScene::selectionChanged,
        this,
        &GraphView::UpdateSelection
    );

    OnGraphChanged();
}

ViewMode GraphView::GetViewMode() const {
    return mode;
}

void GraphView::OnGraphChanged() {
    rebuilding = true;

    selectedIndex = -1;

    items.clear();
    scene->clear();

    if (mode == ViewMode::HasseDiagram) {
        DrawGraph(model->GetHasse());
    } else {
        DrawGraph(model->GetModel().GetGraph());
    }

    rebuilding = false;

    emit TaskSelected(-1);
}

void GraphView::DrawGraph(
    const Graph<Task>& graph
) {
    const GraphModel& data = model->GetModel();

    int count = graph.GetVertexCount();

    if (count == 0) {
        auto* text = scene->addText(
            QStringLiteral(
                "Добавьте первую задачу проекта"
            ),
            QFont("Sans Serif", 14)
        );

        text->setDefaultTextColor(
            QColor("#64748B")
        );

        scene->setSceneRect(
            text->boundingRect().adjusted(
                -100, -100, 100, 100
            )
        );

        return;
    }

    auto levels = data.GetLevels();

    int maxLevel = 0;

    for (int i = 0; i < count; i++) {
        maxLevel = std::max(
            maxLevel,
            levels.Get(i)
        );
    }

    QVector<int> levelCounts(maxLevel + 1, 0);
    QVector<int> levelPositions(maxLevel + 1, 0);

    for (int i = 0; i < count; i++) {
        levelCounts[levels.Get(i)]++;
    }

    constexpr qreal horizontalGap = 100;
    constexpr qreal verticalGap = 40;

    constexpr qreal stepX =
        TaskItem::Width + horizontalGap;

    constexpr qreal stepY =
        TaskItem::Height + verticalGap;

    items.resize(count);

    // Создаём карточки задач

    for (int i = 0; i < count; i++) {
        Task task = data.GetTask(i);

        TaskStatus status = TaskStatus::Blocked;

        if (data.IsCompleted(i)) {
            status = TaskStatus::Completed;
        } else if (data.IsAvailable(i)) {
            status = TaskStatus::Available;
        }

        bool minimal =
            data.GetPredecessors(i).GetCount() == 0;

        bool maximal =
            data.GetSuccessors(i).GetCount() == 0;

        auto* item = new TaskItem(
            i,
            QString::fromStdString(task.name),
            status,
            minimal,
            maximal
        );

        int level = levels.Get(i);
        int position = levelPositions[level]++;

        qreal x = level * stepX;

        qreal y =
            position * stepY -
            (levelCounts[level] - 1) * stepY / 2.0;

        item->setPos(x, y);

        scene->addItem(item);

        items[i] = item;
    }

    // Создаём зависимости

    for (int from = 0; from < count; from++) {
        auto neighbors = graph.GetNeighbors(from);

        for (size_t j = 0;
             j < neighbors.GetCount();
             j++) {

            DrawEdge(from, neighbors.Get(j));
        }
    }

    scene->setSceneRect(
        scene->itemsBoundingRect().adjusted(
            -80, -80, 80, 80
        )
    );
}

void GraphView::DrawEdge(int from, int to) {
    TaskItem* source = items[from];
    TaskItem* target = items[to];

    QPointF start = source->pos() + QPointF(
        TaskItem::Width,
        TaskItem::Height / 2
    );

    QPointF end = target->pos() + QPointF(
        0,
        TaskItem::Height / 2
    );

    qreal middleX = (start.x() + end.x()) / 2;

    QPainterPath path(start);

    path.cubicTo(
        QPointF(middleX, start.y()),
        QPointF(middleX, end.y()),
        end
    );

    QColor color("#94A3B8");

    auto* edge = scene->addPath(
        path,
        QPen(color, 1.8)
    );

    edge->setZValue(0);

    // Наконечник стрелки

    constexpr qreal arrowSize = 10;

    QPolygonF arrow;

    arrow << end
          << end + QPointF(-arrowSize, -5)
          << end + QPointF(-arrowSize, 5);

    auto* arrowItem = scene->addPolygon(
        arrow,
        QPen(Qt::NoPen),
        QBrush(color)
    );

    arrowItem->setZValue(0);
}

void GraphView::UpdateSelection() {
    if (rebuilding)
        return;

    selectedIndex = -1;

    auto selected = scene->selectedItems();

    for (auto* item : selected) {
        auto* task = dynamic_cast<TaskItem*>(item);

        if (task) {
            selectedIndex = task->GetIndex();
            break;
        }
    }

    emit TaskSelected(selectedIndex);
}

void GraphView::wheelEvent(QWheelEvent* event) {
    if (event->angleDelta().y() == 0) {
        event->ignore();
        return;
    }

    qreal factor = event->angleDelta().y() > 0
        ? 1.15
        : 1.0 / 1.15;

    qreal currentScale = transform().m11();
    qreal newScale = currentScale * factor;

    if (newScale >= 0.05 && newScale <= 4.0) {
        scale(factor, factor);
    }

    event->accept();
}

void GraphView::drawBackground(
    QPainter* painter,
    const QRectF& rect
) {
    painter->fillRect(
        rect,
        QColor("#F8FAFC")
    );

    constexpr int gridSize = 24;

    qreal left =
        std::floor(rect.left() / gridSize) * gridSize;

    qreal top =
        std::floor(rect.top() / gridSize) * gridSize;

    painter->setPen(
        QPen(QColor("#CBD5E1"), 1.5)
    );

    for (qreal x = left; x < rect.right(); x += gridSize) {
        for (qreal y = top; y < rect.bottom(); y += gridSize) {
            painter->drawPoint(QPointF(x, y));
        }
    }
}


void GraphView::SelectTask(int index) {
    rebuilding = true;

    scene->clearSelection();

    if (index < 0 || index >= items.size()) {
        selectedIndex = -1;
    } else {
        selectedIndex = index;

        items[index]->setSelected(true);

        centerOn(items[index]);
    }

    rebuilding = false;

    emit TaskSelected(selectedIndex);
}

void GraphView::SetViewMode(ViewMode newMode) {
    if (mode == newMode)
        return;

    int previousIndex = selectedIndex;

    mode = newMode;

    OnGraphChanged();

    if (previousIndex >= 0)
        SelectTask(previousIndex);
}

void GraphView::ResetView() {
    resetTransform();

    fitInView(
        scene->sceneRect(),
        Qt::KeepAspectRatio
    );

    qreal currentScale = transform().m11();

    if (currentScale > 4.0) {
        qreal factor = 4.0 / currentScale;
        scale(factor, factor);
    }

    if (currentScale < 0.05 && currentScale > 0) {
        qreal factor = 0.05 / currentScale;
        scale(factor, factor);
    }
}