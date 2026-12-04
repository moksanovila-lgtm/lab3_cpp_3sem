#pragma once

#include <QObject>
#include <QString>
#include <exception>

#include "GraphModel.hpp"

class QtGraphModel : public QObject {
    Q_OBJECT

private:
    GraphModel model;

    template <typename Action>
    bool Execute(Action action) {
        try {
            action();
        } catch (const std::exception& e) {
            emit ErrorOccurred(
                QString::fromUtf8(e.what())
            );

            return false;
        }

        emit GraphChanged();

        return true;
    }

public:
    explicit QtGraphModel(QObject* parent = nullptr)
        : QObject(parent) {}

    const GraphModel& GetModel() const {
        return model;
    }

    int AddTask(
        const QString& name,
        const QString& description = QString()
    ) {
        int index = -1;

        Execute([&]() {
            index = model.AddTask(
                name.toStdString(),
                description.toStdString()
            );
        });

        return index;
    }

    bool RemoveTask(int index) {
        return Execute([&]() {
            model.RemoveTask(index);
        });
    }

    bool EditTask(
        int index,
        const QString& name,
        const QString& description
    ) {
        return Execute([&]() {
            model.EditTask(
                index,
                name.toStdString(),
                description.toStdString()
            );
        });
    }

    bool AddDependency(int from, int to) {
        return Execute([&]() {
            model.AddDependency(from, to);
        });
    }

    bool RemoveDependency(int from, int to) {
        return Execute([&]() {
            model.RemoveDependency(from, to);
        });
    }

    bool CompleteTask(int index) {
        return Execute([&]() {
            model.CompleteTask(index);
        });
    }

    bool UncompleteTask(int index) {
        return Execute([&]() {
            model.UncompleteTask(index);
        });
    }

    bool Clear() {
        return Execute([&]() {
            model.Clear();
        });
    }

    const Graph<Task>& GetHasse() {
        if (!model.IsHasseBuilt())
            model.BuildHasse();

        return model.GetHasse();
    }

signals:
    void GraphChanged();
    void ErrorOccurred(const QString& message);
};