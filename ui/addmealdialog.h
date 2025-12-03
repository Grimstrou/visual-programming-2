#ifndef ADDMEALDIALOG_H
#define ADDMEALDIALOG_H

#include <QDialog>
#include <QDateTime>

#include "models/meal.h"

class QLineEdit;
class QDoubleSpinBox;
class QDateTimeEdit;
class QDialogButtonBox;

class AddMealDialog : public QDialog
{
    Q_OBJECT
public:
    explicit AddMealDialog(QWidget *parent = nullptr);

    Meal meal() const { return m_meal; }

private slots:
    void accept() override;

private:
    Meal m_meal;

    QDateTimeEdit *m_dateTimeEdit;
    QLineEdit *m_descriptionEdit;
    QDoubleSpinBox *m_caloriesSpin;
    QDialogButtonBox *m_buttons;
};

#endif // ADDMEALDIALOG_H
