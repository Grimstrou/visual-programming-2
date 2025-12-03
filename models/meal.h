#ifndef MEAL_H
#define MEAL_H

#include <QString>
#include <QDateTime>
#include <QJsonObject>

class Meal
{
public:
    Meal();

    const QDateTime &dateTime() const;
    void setDateTime(const QDateTime &dt);

    const QString &description() const;
    void setDescription(const QString &desc);

    double calories() const;
    void setCalories(double calories);

    void read(const QJsonObject &obj);
    void write(QJsonObject &obj) const;

private:
    QDateTime m_dateTime;
    QString m_description;
    double m_calories;
};

#endif 
