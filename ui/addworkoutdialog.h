#ifndef ADDWORKOUTDIALOG_H
#define ADDWORKOUTDIALOG_H

#include <QDialog>
#include <QDateTime>

#include "models/workout.h"

class QLineEdit;
class QSpinBox;
class QDoubleSpinBox;
class QDateTimeEdit;
class QDialogButtonBox;

class AddWorkoutDialog : public QDialog
{
    Q_OBJECT
public:
    explicit AddWorkoutDialog(QWidget *parent = nullptr);

    Workout workout() const { return m_workout; }

private slots:
    void accept() override;

private:
    Workout m_workout;

    QDateTimeEdit *m_dateTimeEdit;
    QLineEdit *m_typeEdit;
    QSpinBox *m_durationSpin;
    QDoubleSpinBox *m_burnedCaloriesSpin;
    QDialogButtonBox *m_buttons;
};

#endif 
