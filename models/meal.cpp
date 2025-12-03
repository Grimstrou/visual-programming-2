#include "meal.h"

Meal::Meal()
    : m_calories(0.0)
{
}

const QDateTime &Meal::dateTime() const { return m_dateTime; }
void Meal::setDateTime(const QDateTime &dt) { m_dateTime = dt; }

const QString &Meal::description() const { return m_description; }
void Meal::setDescription(const QString &desc) { m_description = desc; }

double Meal::calories() const { return m_calories; }
void Meal::setCalories(double calories) { m_calories = calories; }

void Meal::read(const QJsonObject &obj)
{
    m_dateTime = QDateTime::fromString(obj["datetime"].toString(), Qt::ISODate);
    m_description = obj["description"].toString();
    m_calories = obj["calories"].toDouble();
}

void Meal::write(QJsonObject &obj) const
{
    obj["datetime"] = m_dateTime.toString(Qt::ISODate);
    obj["description"] = m_description;
    obj["calories"] = m_calories;
}
