#pragma once

#include <QMainWindow>
#include <QLabel>
#include <QListWidget>
#include <QLineEdit>
#include <QPushButton>
#include <QProgressBar>
#include <QComboBox>

#include "QtGraphModel.hpp"
#include "GraphView.hpp"

class MainWindow : public QMainWindow {
    Q_OBJECT

private:
    QtGraphModel* model;
    GraphView* graphView;

    int selectedIndex = -1;
    bool updating = false;

    // Статистика

    QLabel* totalLabel;
    QLabel* availableLabel;
    QLabel* blockedLabel;
    QLabel* completedLabel;

    QProgressBar* progressBar;

    // Левая панель

    QListWidget* taskList;
    QLineEdit* searchEdit;
    QComboBox* filterBox;

    // Правая панель

    QWidget* detailsPanel;

    QLabel* taskNameLabel;
    QLabel* taskDescriptionLabel;
    QLabel* taskStatusLabel;
    QLabel* taskTypeLabel;

    QListWidget* predecessorsList;
    QListWidget* successorsList;

    QPushButton* completeButton;

    // Создание интерфейса

    QWidget* CreateStatisticsPanel();
    QWidget* CreateLeftPanel();
    QWidget* CreateCenterPanel();
    QWidget* CreateRightPanel();

    QWidget* CreateStatCard(
        const QString& title,
        QLabel*& value
    );

    void CreateMenu();

    // Обновление интерфейса

    void UpdateStatistics();
    void UpdateTaskList();
    void UpdateDetails();

    // Управление зависимостями

    void AddDependency(bool predecessor);
    void RemoveDependency(bool predecessor);

    bool HasSelectedTask() const;

private slots:
    void OnGraphChanged();
    void OnTaskSelected(int index);

    void OnAddTask();
    void OnEditTask();
    void OnRemoveTask();

    void OnToggleCompleted();
    void OnClearProject();

public:
    explicit MainWindow(
        QWidget* parent = nullptr
    );
};