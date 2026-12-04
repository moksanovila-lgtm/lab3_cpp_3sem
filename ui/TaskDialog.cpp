#include "TaskDialog.hpp"

#include <QVBoxLayout>
#include <QFormLayout>
#include <QLabel>
#include <QPushButton>

TaskDialog::TaskDialog(QWidget* parent)
    : QDialog(parent) {

    setWindowTitle(
        QStringLiteral("Новая задача")
    );

    setMinimumWidth(420);

    nameEdit = new QLineEdit(this);

    nameEdit->setPlaceholderText(
        QStringLiteral("Название задачи")
    );

    descriptionEdit = new QTextEdit(this);

    descriptionEdit->setPlaceholderText(
        QStringLiteral("Описание задачи")
    );

    descriptionEdit->setAcceptRichText(false);
    descriptionEdit->setMinimumHeight(120);

    buttons = new QDialogButtonBox(
        QDialogButtonBox::Ok |
        QDialogButtonBox::Cancel,
        this
    );

    auto* okButton =
        buttons->button(QDialogButtonBox::Ok);

    okButton->setText(
        QStringLiteral("Создать")
    );

    okButton->setEnabled(false);

    buttons->button(
        QDialogButtonBox::Cancel
    )->setText(QStringLiteral("Отмена"));

    auto* form = new QFormLayout;

    form->addRow(
        QStringLiteral("Название:"),
        nameEdit
    );

    form->addRow(
        QStringLiteral("Описание:"),
        descriptionEdit
    );

    auto* layout = new QVBoxLayout(this);

    layout->setContentsMargins(24, 24, 24, 24);
    layout->setSpacing(16);

    layout->addLayout(form);
    layout->addWidget(buttons);

    connect(
        nameEdit,
        &QLineEdit::textChanged,
        this,
        [okButton](const QString& text) {
            okButton->setEnabled(
                !text.trimmed().isEmpty()
            );
        }
    );

    connect(
        buttons,
        &QDialogButtonBox::accepted,
        this,
        &QDialog::accept
    );

    connect(
        buttons,
        &QDialogButtonBox::rejected,
        this,
        &QDialog::reject
    );
}

QString TaskDialog::GetName() const {
    return nameEdit->text().trimmed();
}

QString TaskDialog::GetDescription() const {
    return descriptionEdit->toPlainText();
}

void TaskDialog::SetTask(
    const QString& name,
    const QString& description
) {
    setWindowTitle(
        QStringLiteral("Редактирование задачи")
    );

    nameEdit->setText(name);
    descriptionEdit->setPlainText(description);

    buttons->button(
        QDialogButtonBox::Ok
    )->setText(QStringLiteral("Сохранить"));
}