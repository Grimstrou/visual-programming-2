#include "workout.h"

Workout::Workout()
    : m_durationMinutes(0), m_burnedCalories(0.0)
{
}

const QDateTime &Workout::dateTime() const { return m_dateTime; }
void Workout::setDateTime(const QDateTime &dt) { m_dateTime = dt; }

const QString &Workout::type() const { return m_type; }
void Workout::setType(const QString &type) { m_type = type; }

int Workout::durationMinutes() const { return m_durationMinutes; }
void Workout::setDurationMinutes(int minutes) { m_durationMinutes = minutes; }

double Workout::burnedCalories() const { return m_burnedCalories; }
void Workout::setBurnedCalories(double calories) { m_burnedCalories = calories; }

void Workout::read(const QJsonObject &obj)
{
    m_dateTime = QDateTime::fromString(obj["datetime"].toString(), Qt::ISODate);
    m_type = obj["type"].toString();
    m_durationMinutes = obj["duration"].toInt();
    m_burnedCalories = obj["burnedCalories"].toDouble();
}

void Workout::write(QJsonObject &obj) const
{
    obj["datetime"] = m_dateTime.toString(Qt::ISODate);
    obj["type"] = m_type;
    obj["duration"] = m_durationMinutes;
    obj["burnedCalories"] = m_burnedCalories;
}
