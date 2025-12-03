#ifndef WORKOUT_H
#define WORKOUT_H

#include <QString>
#include <QDateTime>
#include <QJsonObject>

class Workout
{
public:
    Workout();

    const QDateTime &dateTime() const;
    void setDateTime(const QDateTime &dt);

    const QString &type() const;
    void setType(const QString &type);

    int durationMinutes() const;
    void setDurationMinutes(int minutes);

    double burnedCalories() const;
    void setBurnedCalories(double calories);

    void read(const QJsonObject &obj);
    void write(QJsonObject &obj) const;

private:
    QDateTime m_dateTime;
    QString m_type;
    int m_durationMinutes;
    double m_burnedCalories;
};

#endif // WORKOUT_H
