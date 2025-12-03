#include "addworkoutdialog.h"

#include <QVBoxLayout>
#include <QFormLayout>
#include <QLineEdit>
#include <QSpinBox>
#include <QDoubleSpinBox>
#include <QDateTimeEdit>
#include <QDialogButtonBox>

AddWorkoutDialog::AddWorkoutDialog(QWidget *parent)
    : QDialog(parent)
{
    setWindowTitle(tr("Добавить тренировку"));

    auto *mainLayout = new QVBoxLayout(this);
    auto *formLayout = new QFormLayout();

    m_dateTimeEdit = new QDateTimeEdit(QDateTime::currentDateTime(), this);
    m_dateTimeEdit->setCalendarPopup(true);
    m_typeEdit = new QLineEdit(this);
    m_durationSpin = new QSpinBox(this);
    m_durationSpin->setRange(0, 600);
    m_burnedCaloriesSpin = new QDoubleSpinBox(this);
    m_burnedCaloriesSpin->setRange(0.0, 5000.0);

    formLayout->addRow(tr("Дата и время:"), m_dateTimeEdit);
    formLayout->addRow(tr("Тип:"), m_typeEdit);
    formLayout->addRow(tr("Длительность (мин):"), m_durationSpin);
    formLayout->addRow(tr("Сожжённые калории:"), m_burnedCaloriesSpin);

    mainLayout->addLayout(formLayout);

    m_buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel,
                                     Qt::Horizontal, this);
    connect(m_buttons, &QDialogButtonBox::accepted, this, &AddWorkoutDialog::accept);
    connect(m_buttons, &QDialogButtonBox::rejected, this, &AddWorkoutDialog::reject);

    mainLayout->addWidget(m_buttons);
}

void AddWorkoutDialog::accept()
{
    m_workout.setDateTime(m_dateTimeEdit->dateTime());
    m_workout.setType(m_typeEdit->text());
    m_workout.setDurationMinutes(m_durationSpin->value());
    m_workout.setBurnedCalories(m_burnedCaloriesSpin->value());

    QDialog::accept();
}
