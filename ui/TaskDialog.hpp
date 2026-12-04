#pragma once

#include <QDialog>
#include <QLineEdit>
#include <QTextEdit>
#include <QDialogButtonBox>

class TaskDialog : public QDialog {
private:
    QLineEdit* nameEdit;
    QTextEdit* descriptionEdit;
    QDialogButtonBox* buttons;

public:
    explicit TaskDialog(QWidget* parent = nullptr);

    QString GetName() const;
    QString GetDescription() const;

    void SetTask(
        const QString& name,
        const QString& description
    );
};