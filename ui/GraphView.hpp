#pragma once

#include <QGraphicsView>
#include <QGraphicsScene>
#include <QVector>

#include "QtGraphModel.hpp"
#include "TaskItem.hpp"
#include "Graph.hpp"
#include "Task.hpp"

enum class ViewMode {
    FullGraph,
    HasseDiagram
};

class GraphView : public QGraphicsView {
    Q_OBJECT

private:
    QGraphicsScene* scene;
    QtGraphModel* model;

    QVector<TaskItem*> items;

    ViewMode mode = ViewMode::FullGraph;

    int selectedIndex = -1;

    bool rebuilding = false;

    void DrawGraph(const Graph<Task>& graph);
    void DrawEdge(int from, int to);

    void UpdateSelection();

public:
    explicit GraphView(
        QtGraphModel* model,
        QWidget* parent = nullptr
    );

    void SetViewMode(ViewMode mode);
    ViewMode GetViewMode() const;

    void SelectTask(int index);
    void ResetView();

public slots:
    void OnGraphChanged();

signals:
    void TaskSelected(int index);

protected:
    void wheelEvent(QWheelEvent* event) override;

    void drawBackground(
        QPainter* painter,
        const QRectF& rect
    ) override;
};