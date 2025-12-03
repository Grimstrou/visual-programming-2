#include "addmealdialog.h"

#include <QVBoxLayout>
#include <QFormLayout>
#include <QLineEdit>
#include <QDoubleSpinBox>
#include <QDateTimeEdit>
#include <QDialogButtonBox>

AddMealDialog::AddMealDialog(QWidget *parent)
    : QDialog(parent)
{
    setWindowTitle(tr("Добавить приём пищи"));

    auto *mainLayout = new QVBoxLayout(this);
    auto *formLayout = new QFormLayout();

    m_dateTimeEdit = new QDateTimeEdit(QDateTime::currentDateTime(), this);
    m_dateTimeEdit->setCalendarPopup(true);
    m_descriptionEdit = new QLineEdit(this);
    m_caloriesSpin = new QDoubleSpinBox(this);
    m_caloriesSpin->setRange(0.0, 5000.0);

    formLayout->addRow(tr("Дата и время:"), m_dateTimeEdit);
    formLayout->addRow(tr("Описание:"), m_descriptionEdit);
    formLayout->addRow(tr("Калории:"), m_caloriesSpin);

    mainLayout->addLayout(formLayout);

    m_buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel,
                                     Qt::Horizontal, this);
    connect(m_buttons, &QDialogButtonBox::accepted, this, &AddMealDialog::accept);
    connect(m_buttons, &QDialogButtonBox::rejected, this, &AddMealDialog::reject);

    mainLayout->addWidget(m_buttons);
}

void AddMealDialog::accept()
{
    m_meal.setDateTime(m_dateTimeEdit->dateTime());
    m_meal.setDescription(m_descriptionEdit->text());
    m_meal.setCalories(m_caloriesSpin->value());

    QDialog::accept();
}
