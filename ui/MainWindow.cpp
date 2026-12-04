#include "MainWindow.hpp"
#include "TaskDialog.hpp"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QSplitter>
#include <QFrame>
#include <QScrollArea>
#include <QMessageBox>
#include <QInputDialog>
#include <QMenuBar>
#include <QStatusBar>
#include <QSignalBlocker>
#include <QVariant>
#include <QColor>
#include <QBrush>
#include <QAction>
#include <QKeySequence>
#include <QStringList>

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent) {

    model = new QtGraphModel(this);

    setWindowTitle(
        QStringLiteral("ProjectFlow — Планировщик проекта")
    );

    resize(1440, 850);
    setMinimumSize(1000, 650);

    auto* central = new QWidget(this);
    auto* layout = new QVBoxLayout(central);

    layout->setContentsMargins(16, 16, 16, 16);
    layout->setSpacing(12);

    layout->addWidget(CreateStatisticsPanel());

    auto* splitter = new QSplitter(
        Qt::Horizontal,
        central
    );

    splitter->addWidget(CreateLeftPanel());
    splitter->addWidget(CreateCenterPanel());
    splitter->addWidget(CreateRightPanel());

    splitter->setStretchFactor(0, 0);
    splitter->setStretchFactor(1, 1);
    splitter->setStretchFactor(2, 0);

    splitter->setSizes({260, 850, 300});
    splitter->setChildrenCollapsible(false);

    layout->addWidget(splitter, 1);

    setCentralWidget(central);

    CreateMenu();

    connect(
        model,
        &QtGraphModel::GraphChanged,
        this,
        &MainWindow::OnGraphChanged
    );

    connect(
        model,
        &QtGraphModel::ErrorOccurred,
        this,
        [this](const QString& message) {
            QMessageBox::warning(
                this,
                QStringLiteral("Ошибка"),
                message
            );
        }
    );

    connect(
        graphView,
        &GraphView::TaskSelected,
        this,
        &MainWindow::OnTaskSelected
    );

    OnGraphChanged();
}


// Создание карточки статистики

QWidget* MainWindow::CreateStatCard(
    const QString& title,
    QLabel*& value
) {
    auto* card = new QFrame(this);

    card->setObjectName("statCard");

    auto* layout = new QVBoxLayout(card);

    layout->setContentsMargins(16, 12, 16, 12);
    layout->setSpacing(4);

    auto* titleLabel = new QLabel(title, card);

    titleLabel->setObjectName("statTitle");

    value = new QLabel("0", card);

    value->setObjectName("statValue");

    layout->addWidget(titleLabel);
    layout->addWidget(value);

    return card;
}


// Верхняя панель статистики

QWidget* MainWindow::CreateStatisticsPanel() {
    auto* panel = new QWidget(this);

    auto* layout = new QVBoxLayout(panel);

    layout->setContentsMargins(0, 0, 0, 0);

    auto* cards = new QHBoxLayout;

    cards->addWidget(
        CreateStatCard(
            QStringLiteral("Всего задач"),
            totalLabel
        )
    );

    cards->addWidget(
        CreateStatCard(
            QStringLiteral("Доступно"),
            availableLabel
        )
    );

    cards->addWidget(
        CreateStatCard(
            QStringLiteral("Заблокировано"),
            blockedLabel
        )
    );

    cards->addWidget(
        CreateStatCard(
            QStringLiteral("Выполнено"),
            completedLabel
        )
    );

    availableLabel->setStyleSheet(
        "color: #6366F1;"
    );

    completedLabel->setStyleSheet(
        "color: #16A34A;"
    );

    progressBar = new QProgressBar(panel);

    progressBar->setRange(0, 100);
    progressBar->setValue(0);

    progressBar->setFormat(
        QStringLiteral("Прогресс проекта: %p%")
    );

    layout->addLayout(cards);
    layout->addWidget(progressBar);

    return panel;
}


// Левая панель со списком задач

QWidget* MainWindow::CreateLeftPanel() {
    auto* panel = new QFrame(this);

    panel->setObjectName("panel");
    panel->setMinimumWidth(220);

    auto* layout = new QVBoxLayout(panel);

    auto* title = new QLabel(
        QStringLiteral("Задачи проекта"),
        panel
    );

    title->setObjectName("sectionTitle");

    auto* addButton = new QPushButton(
        QStringLiteral("+ Новая задача"),
        panel
    );

    addButton->setObjectName("primaryButton");

    searchEdit = new QLineEdit(panel);

    searchEdit->setPlaceholderText(
        QStringLiteral("Поиск задач...")
    );

    searchEdit->setClearButtonEnabled(true);

    filterBox = new QComboBox(panel);

    filterBox->addItems({
        QStringLiteral("Все задачи"),
        QStringLiteral("Доступные"),
        QStringLiteral("Заблокированные"),
        QStringLiteral("Выполненные"),
        QStringLiteral("Стартовые"),
        QStringLiteral("Финальные")
    });

    taskList = new QListWidget(panel);

    taskList->setSpacing(3);

    layout->addWidget(title);
    layout->addWidget(addButton);
    layout->addWidget(searchEdit);
    layout->addWidget(filterBox);
    layout->addWidget(taskList, 1);

    connect(
        addButton,
        &QPushButton::clicked,
        this,
        &MainWindow::OnAddTask
    );

    connect(
        searchEdit,
        &QLineEdit::textChanged,
        this,
        [this]() {
            UpdateTaskList();
        }
    );

    connect(
        filterBox,
        QOverload<int>::of(
            &QComboBox::currentIndexChanged
        ),
        this,
        [this](int) {
            UpdateTaskList();
        }
    );

    connect(
        taskList,
        &QListWidget::currentItemChanged,
        this,
        [this](
            QListWidgetItem* current,
            QListWidgetItem*
        ) {
            if (updating)
                return;

            if (!current) {
                graphView->SelectTask(-1);
                return;
            }

            int index = current->data(
                Qt::UserRole
            ).toInt();

            graphView->SelectTask(index);
        }
    );

    connect(
        taskList,
        &QListWidget::itemDoubleClicked,
        this,
        [this](QListWidgetItem* item) {
            int index = item->data(
                Qt::UserRole
            ).toInt();

            graphView->SelectTask(index);

            OnEditTask();
        }
    );

    return panel;
}


// Центральная панель с графом

QWidget* MainWindow::CreateCenterPanel() {
    auto* panel = new QFrame(this);

    panel->setObjectName("panel");

    auto* layout = new QVBoxLayout(panel);

    auto* toolbar = new QHBoxLayout;

    auto* modeBox = new QComboBox(panel);

    modeBox->addItem(
        QStringLiteral("Исходный граф")
    );

    modeBox->addItem(
        QStringLiteral("Диаграмма Хассе")
    );

    auto* fitButton = new QPushButton(
        QStringLiteral("Вписать"),
        panel
    );

    auto* zoomIn = new QPushButton(
        "+",
        panel
    );

    auto* zoomOut = new QPushButton(
        QStringLiteral("−"),
        panel
    );

    zoomIn->setFixedWidth(34);
    zoomOut->setFixedWidth(34);

    toolbar->addWidget(modeBox);
    toolbar->addStretch();
    toolbar->addWidget(zoomOut);
    toolbar->addWidget(zoomIn);
    toolbar->addWidget(fitButton);

    graphView = new GraphView(model, panel);

    layout->addLayout(toolbar);
    layout->addWidget(graphView, 1);

    connect(
        modeBox,
        QOverload<int>::of(
            &QComboBox::currentIndexChanged
        ),
        this,
        [this](int index) {
            graphView->SetViewMode(
                index == 0
                    ? ViewMode::FullGraph
                    : ViewMode::HasseDiagram
            );
        }
    );

    connect(
        fitButton,
        &QPushButton::clicked,
        graphView,
        &GraphView::ResetView
    );

    connect(
        zoomIn,
        &QPushButton::clicked,
        this,
        [this]() {
            if (graphView->transform().m11()
                    * 1.15 <= 4.0) {

                graphView->scale(1.15, 1.15);
            }
        }
    );

    connect(
        zoomOut,
        &QPushButton::clicked,
        this,
        [this]() {
            if (graphView->transform().m11()
                    / 1.15 >= 0.05) {

                graphView->scale(
                    1.0 / 1.15,
                    1.0 / 1.15
                );
            }
        }
    );

    return panel;
}


// Правая панель со свойствами задачи

QWidget* MainWindow::CreateRightPanel() {
    auto* panel = new QFrame(this);

    panel->setObjectName("panel");
    panel->setMinimumWidth(260);

    auto* layout = new QVBoxLayout(panel);

    auto* title = new QLabel(
        QStringLiteral("Свойства задачи"),
        panel
    );

    title->setObjectName("sectionTitle");

    layout->addWidget(title);

    auto* scroll = new QScrollArea(panel);

    scroll->setWidgetResizable(true);
    scroll->setFrameShape(QFrame::NoFrame);

    detailsPanel = new QWidget;

    auto* details = new QVBoxLayout(detailsPanel);

    details->setContentsMargins(0, 0, 0, 0);
    details->setSpacing(10);

    taskNameLabel = new QLabel(detailsPanel);

    taskNameLabel->setObjectName("taskTitle");
    taskNameLabel->setWordWrap(true);
    taskNameLabel->setTextFormat(Qt::PlainText);

    taskStatusLabel = new QLabel(detailsPanel);
    taskTypeLabel = new QLabel(detailsPanel);

    taskDescriptionLabel = new QLabel(detailsPanel);

    taskDescriptionLabel->setWordWrap(true);
    taskDescriptionLabel->setTextFormat(
        Qt::PlainText
    );

    completeButton = new QPushButton(detailsPanel);

    completeButton->setObjectName("successButton");

    details->addWidget(taskNameLabel);
    details->addWidget(taskStatusLabel);
    details->addWidget(taskTypeLabel);
    details->addWidget(taskDescriptionLabel);
    details->addWidget(completeButton);


    // Предшественники

    auto* predecessorsTitle = new QLabel(
        QStringLiteral("Предшественники"),
        detailsPanel
    );

    predecessorsTitle->setObjectName("sectionTitle");

    predecessorsList = new QListWidget(detailsPanel);

    predecessorsList->setMinimumHeight(100);

    auto* addPredecessor = new QPushButton(
        QStringLiteral("+ Добавить"),
        detailsPanel
    );

    auto* removePredecessor = new QPushButton(
        QStringLiteral("Удалить"),
        detailsPanel
    );

    auto* predecessorButtons = new QHBoxLayout;

    predecessorButtons->addWidget(addPredecessor);
    predecessorButtons->addWidget(removePredecessor);

    details->addWidget(predecessorsTitle);
    details->addWidget(predecessorsList);
    details->addLayout(predecessorButtons);


    // Последователи

    auto* successorsTitle = new QLabel(
        QStringLiteral("Последователи"),
        detailsPanel
    );

    successorsTitle->setObjectName("sectionTitle");

    successorsList = new QListWidget(detailsPanel);

    successorsList->setMinimumHeight(100);

    auto* addSuccessor = new QPushButton(
        QStringLiteral("+ Добавить"),
        detailsPanel
    );

    auto* removeSuccessor = new QPushButton(
        QStringLiteral("Удалить"),
        detailsPanel
    );

    auto* successorButtons = new QHBoxLayout;

    successorButtons->addWidget(addSuccessor);
    successorButtons->addWidget(removeSuccessor);

    details->addWidget(successorsTitle);
    details->addWidget(successorsList);
    details->addLayout(successorButtons);


    // Управление задачей

    auto* editButton = new QPushButton(
        QStringLiteral("Редактировать"),
        detailsPanel
    );

    auto* deleteButton = new QPushButton(
        QStringLiteral("Удалить задачу"),
        detailsPanel
    );

    deleteButton->setObjectName("dangerButton");

    details->addSpacing(12);
    details->addWidget(editButton);
    details->addWidget(deleteButton);
    details->addStretch();

    scroll->setWidget(detailsPanel);

    layout->addWidget(scroll, 1);


    // Подключение сигналов

    connect(
        completeButton,
        &QPushButton::clicked,
        this,
        &MainWindow::OnToggleCompleted
    );

    connect(
        editButton,
        &QPushButton::clicked,
        this,
        &MainWindow::OnEditTask
    );

    connect(
        deleteButton,
        &QPushButton::clicked,
        this,
        &MainWindow::OnRemoveTask
    );

    connect(
        addPredecessor,
        &QPushButton::clicked,
        this,
        [this]() {
            AddDependency(true);
        }
    );

    connect(
        removePredecessor,
        &QPushButton::clicked,
        this,
        [this]() {
            RemoveDependency(true);
        }
    );

    connect(
        addSuccessor,
        &QPushButton::clicked,
        this,
        [this]() {
            AddDependency(false);
        }
    );

    connect(
        removeSuccessor,
        &QPushButton::clicked,
        this,
        [this]() {
            RemoveDependency(false);
        }
    );

    return panel;
}


// Проверка выбранной задачи

bool MainWindow::HasSelectedTask() const {
    return selectedIndex >= 0 &&
           selectedIndex <
               model->GetModel().GetTaskCount();
}


// Обновление статистики проекта

void MainWindow::UpdateStatistics() {
    const GraphModel& data = model->GetModel();

    int total = data.GetTaskCount();

    int completed = data.GetCompletedCount();

    int available = static_cast<int>(
        data.FindAvailable().GetCount()
    );

    int blocked = total - completed - available;

    totalLabel->setText(
        QString::number(total)
    );

    completedLabel->setText(
        QString::number(completed)
    );

    availableLabel->setText(
        QString::number(available)
    );

    blockedLabel->setText(
        QString::number(blocked)
    );

    progressBar->setValue(
        static_cast<int>(data.GetProgress())
    );

    statusBar()->showMessage(
        data.CheckCycles()
            ? QStringLiteral(
                "План корректен. Циклов нет."
            )
            : QStringLiteral(
                "Обнаружен цикл."
            )
    );
}


// Обновление списка задач

void MainWindow::UpdateTaskList() {
    QSignalBlocker blocker(taskList);

    taskList->clear();

    const GraphModel& data = model->GetModel();

    QString search = searchEdit->text().trimmed();

    int filter = filterBox->currentIndex();

    for (int i = 0; i < data.GetTaskCount(); i++) {
        Task task = data.GetTask(i);

        QString name = QString::fromStdString(
            task.name
        );

        if (!name.contains(
                search,
                Qt::CaseInsensitive
            )) {
            continue;
        }

        bool completed = data.IsCompleted(i);
        bool available = data.IsAvailable(i);

        bool minimal =
            data.GetPredecessors(i).GetCount() == 0;

        bool maximal =
            data.GetSuccessors(i).GetCount() == 0;

        if (filter == 1 && !available)
            continue;

        if (filter == 2 && (available || completed))
            continue;

        if (filter == 3 && !completed)
            continue;

        if (filter == 4 && !minimal)
            continue;

        if (filter == 5 && !maximal)
            continue;

        auto* item = new QListWidgetItem;

        item->setData(Qt::UserRole, i);

        item->setToolTip(name);

        if (completed) {
            item->setText(
                QStringLiteral("✓  ") + name
            );

            item->setForeground(
                QBrush(QColor("#16A34A"))
            );
        } else if (available) {
            item->setText(
                QStringLiteral("●  ") + name
            );

            item->setForeground(
                QBrush(QColor("#6366F1"))
            );
        } else {
            item->setText(
                QStringLiteral("○  ") + name
            );

            item->setForeground(
                QBrush(QColor("#64748B"))
            );
        }

        taskList->addItem(item);

        if (i == selectedIndex)
            taskList->setCurrentItem(item);
    }
}


// Обновление свойств выбранной задачи

void MainWindow::UpdateDetails() {
    bool valid = HasSelectedTask();

    detailsPanel->setEnabled(valid);

    predecessorsList->clear();
    successorsList->clear();

    if (!valid) {
        taskNameLabel->setText(
            QStringLiteral("Выберите задачу")
        );

        taskDescriptionLabel->clear();
        taskStatusLabel->clear();
        taskTypeLabel->clear();

        completeButton->setText(
            QStringLiteral("Выполнить задачу")
        );

        return;
    }

    const GraphModel& data = model->GetModel();

    Task task = data.GetTask(selectedIndex);

    taskNameLabel->setText(
        QString::fromStdString(task.name)
    );

    taskDescriptionLabel->setText(
        task.description.empty()
            ? QStringLiteral("Нет описания")
            : QString::fromStdString(
                task.description
            )
    );

    bool completed = data.IsCompleted(selectedIndex);
    bool available = data.IsAvailable(selectedIndex);

    if (completed) {
        taskStatusLabel->setText(
            QStringLiteral("Выполнено")
        );

        taskStatusLabel->setStyleSheet(
            "color: #16A34A;"
        );
    } else if (available) {
        taskStatusLabel->setText(
            QStringLiteral("Доступно к выполнению")
        );

        taskStatusLabel->setStyleSheet(
            "color: #6366F1;"
        );
    } else {
        taskStatusLabel->setText(
            QStringLiteral("Заблокировано")
        );

        taskStatusLabel->setStyleSheet(
            "color: #64748B;"
        );
    }

    auto predecessors =
        data.GetPredecessors(selectedIndex);

    auto successors =
        data.GetSuccessors(selectedIndex);

    bool minimal = predecessors.GetCount() == 0;
    bool maximal = successors.GetCount() == 0;

    if (minimal && maximal) {
        taskTypeLabel->setText(
            QStringLiteral("Независимая задача")
        );
    } else if (minimal) {
        taskTypeLabel->setText(
            QStringLiteral("Стартовая задача")
        );
    } else if (maximal) {
        taskTypeLabel->setText(
            QStringLiteral("Финальная задача")
        );
    } else {
        taskTypeLabel->setText(
            QStringLiteral("Промежуточная задача")
        );
    }

    completeButton->setText(
        completed
            ? QStringLiteral("Отменить выполнение")
            : QStringLiteral("Отметить выполненной")
    );

    completeButton->setEnabled(
        completed || available
    );


    // Список предшественников

    for (size_t i = 0;
         i < predecessors.GetCount();
         i++) {

        int index = predecessors.Get(i);

        Task predecessor = data.GetTask(index);

        auto* item = new QListWidgetItem(
            QString::fromStdString(
                predecessor.name
            )
        );

        item->setData(Qt::UserRole, index);

        if (data.IsCompleted(index)) {
            item->setText(
                QStringLiteral("✓  ") + item->text()
            );

            item->setForeground(
                QBrush(QColor("#16A34A"))
            );
        }

        predecessorsList->addItem(item);
    }


    // Список последователей

    for (size_t i = 0;
         i < successors.GetCount();
         i++) {

        int index = successors.Get(i);

        Task successor = data.GetTask(index);

        auto* item = new QListWidgetItem(
            QString::fromStdString(
                successor.name
            )
        );

        item->setData(Qt::UserRole, index);

        if (data.IsCompleted(index)) {
            item->setText(
                QStringLiteral("✓  ") + item->text()
            );

            item->setForeground(
                QBrush(QColor("#16A34A"))
            );
        }

        successorsList->addItem(item);
    }
}


// Обновление интерфейса при изменении модели

void MainWindow::OnGraphChanged() {
    updating = true;

    selectedIndex = -1;

    UpdateStatistics();
    UpdateTaskList();
    UpdateDetails();

    updating = false;
}


// Обработка выбора задачи

void MainWindow::OnTaskSelected(int index) {
    if (updating)
        return;

    selectedIndex = index;

    updating = true;

    {
        QSignalBlocker blocker(taskList);

        taskList->setCurrentRow(-1);

        for (int i = 0; i < taskList->count(); i++) {
            auto* item = taskList->item(i);

            if (item->data(Qt::UserRole).toInt()
                    == index) {

                taskList->setCurrentItem(item);
                break;
            }
        }
    }

    UpdateDetails();

    updating = false;
}


// Добавление задачи

void MainWindow::OnAddTask() {
    TaskDialog dialog(this);

    if (dialog.exec() != QDialog::Accepted)
        return;

    int index = model->AddTask(
        dialog.GetName(),
        dialog.GetDescription()
    );

    if (index >= 0)
        graphView->SelectTask(index);
}


// Редактирование задачи

void MainWindow::OnEditTask() {
    if (!HasSelectedTask())
        return;

    int index = selectedIndex;

    Task task = model->GetModel().GetTask(index);

    TaskDialog dialog(this);

    dialog.SetTask(
        QString::fromStdString(task.name),
        QString::fromStdString(task.description)
    );

    if (dialog.exec() != QDialog::Accepted)
        return;

    if (model->EditTask(
            index,
            dialog.GetName(),
            dialog.GetDescription()
        )) {

        graphView->SelectTask(index);
    }
}


// Удаление задачи

void MainWindow::OnRemoveTask() {
    if (!HasSelectedTask())
        return;

    int index = selectedIndex;

    QString name = QString::fromStdString(
        model->GetModel().GetTask(index).name
    );

    auto answer = QMessageBox::question(
        this,
        QStringLiteral("Удаление задачи"),
        QStringLiteral(
            "Удалить задачу «%1» "
            "и все её зависимости?"
        ).arg(name),
        QMessageBox::Yes | QMessageBox::No,
        QMessageBox::No
    );

    if (answer == QMessageBox::Yes)
        model->RemoveTask(index);
}


// Изменение состояния задачи

void MainWindow::OnToggleCompleted() {
    if (!HasSelectedTask())
        return;

    int index = selectedIndex;

    bool success;

    if (model->GetModel().IsCompleted(index)) {
        success = model->UncompleteTask(index);
    } else {
        success = model->CompleteTask(index);
    }

    if (success)
        graphView->SelectTask(index);
}


// Добавление зависимости

void MainWindow::AddDependency(bool predecessor) {
    if (!HasSelectedTask())
        return;

    int index = selectedIndex;

    const GraphModel& data = model->GetModel();

    QStringList names;

    for (int i = 0; i < data.GetTaskCount(); i++) {
        if (i == index)
            continue;

        int from = predecessor ? i : index;
        int to = predecessor ? index : i;

        if (data.HasDependency(from, to))
            continue;

        names.append(
            QString::fromStdString(
                data.GetTask(i).name
            )
        );
    }

    if (names.isEmpty()) {
        QMessageBox::information(
            this,
            QStringLiteral("Зависимости"),
            QStringLiteral(
                "Нет задач для добавления зависимости."
            )
        );

        return;
    }

    bool accepted = false;

    QString name = QInputDialog::getItem(
        this,
        predecessor
            ? QStringLiteral(
                "Добавить предшественника"
            )
            : QStringLiteral(
                "Добавить последователя"
            ),
        QStringLiteral("Выберите задачу:"),
        names,
        0,
        false,
        &accepted
    );

    if (!accepted)
        return;

    int other = data.FindTask(
        name.toStdString()
    );

    if (other < 0)
        return;

    int from = predecessor ? other : index;
    int to = predecessor ? index : other;

    if (model->AddDependency(from, to))
        graphView->SelectTask(index);
}


// Удаление зависимости

void MainWindow::RemoveDependency(bool predecessor) {
    if (!HasSelectedTask())
        return;

    int index = selectedIndex;

    QListWidget* list = predecessor
        ? predecessorsList
        : successorsList;

    auto* item = list->currentItem();

    if (!item) {
        QMessageBox::information(
            this,
            QStringLiteral("Зависимости"),
            QStringLiteral(
                "Сначала выберите зависимость."
            )
        );

        return;
    }

    int other = item->data(
        Qt::UserRole
    ).toInt();

    int from = predecessor ? other : index;
    int to = predecessor ? index : other;

    if (model->RemoveDependency(from, to))
        graphView->SelectTask(index);
}


// Создание меню приложения

void MainWindow::CreateMenu() {
    auto* fileMenu = menuBar()->addMenu(
        QStringLiteral("Файл")
    );

    auto* newAction = fileMenu->addAction(
        QStringLiteral("Новый проект")
    );

    newAction->setShortcut(QKeySequence::New);

    fileMenu->addSeparator();

    auto* exitAction = fileMenu->addAction(
        QStringLiteral("Выход")
    );

    auto* taskMenu = menuBar()->addMenu(
        QStringLiteral("Задачи")
    );

    auto* addAction = taskMenu->addAction(
        QStringLiteral("Добавить задачу")
    );

    addAction->setShortcut(
        QKeySequence("Ctrl+Shift+N")
    );

    auto* editAction = taskMenu->addAction(
        QStringLiteral("Редактировать задачу")
    );

    auto* viewMenu = menuBar()->addMenu(
        QStringLiteral("Вид")
    );

    auto* fitAction = viewMenu->addAction(
        QStringLiteral("Вписать граф в окно")
    );

    connect(
        newAction,
        &QAction::triggered,
        this,
        &MainWindow::OnClearProject
    );

    connect(
        exitAction,
        &QAction::triggered,
        this,
        &QWidget::close
    );

    connect(
        addAction,
        &QAction::triggered,
        this,
        &MainWindow::OnAddTask
    );

    connect(
        editAction,
        &QAction::triggered,
        this,
        &MainWindow::OnEditTask
    );

    connect(
        fitAction,
        &QAction::triggered,
        graphView,
        &GraphView::ResetView
    );
}


// Очистка проекта

void MainWindow::OnClearProject() {
    if (model->GetModel().GetTaskCount() == 0)
        return;

    auto answer = QMessageBox::question(
        this,
        QStringLiteral("Новый проект"),
        QStringLiteral(
            "Очистить текущий проект? "
            "Все задачи будут удалены."
        ),
        QMessageBox::Yes | QMessageBox::No,
        QMessageBox::No
    );

    if (answer == QMessageBox::Yes)
        model->Clear();
}