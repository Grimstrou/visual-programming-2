#include "userselectiondialog.h"

#include <QVBoxLayout>
#include <QListWidget>
#include <QPushButton>
#include <QFileDialog>

UserSelectionDialog::UserSelectionDialog(QWidget *parent)
    : QDialog(parent)
{
    setWindowTitle(tr("Выбор дневника пользователя"));

    auto *layout = new QVBoxLayout(this);
    m_list = new QListWidget(this);
    m_browseButton = new QPushButton(tr("Обзор..."), this);

    layout->addWidget(m_list);
    layout->addWidget(m_browseButton);

    connect(m_browseButton, &QPushButton::clicked,
            this, &UserSelectionDialog::chooseFile);
}

QString UserSelectionDialog::selectedFile() const
{
    auto *item = m_list->currentItem();
    return item ? item->text() : QString();
}

void UserSelectionDialog::chooseFile()
{
    const QString filePath = QFileDialog::getOpenFileName(this, tr("Выбрать дневник"), QString(), tr("JSON files (*.json);;All files (*.*)"));
    if (!filePath.isEmpty()) {
        m_list->addItem(filePath);
    }
}
