#ifndef USER_H
#define USER_H

#include <QString>
#include <QJsonObject>

class User
{
public:
    enum class Goal {
        LoseWeight,
        GainWeight,
        Maintain
    };

    User();

    const QString &name() const;
    void setName(const QString &name);

    double weight() const;
    void setWeight(double weight);

    double height() const;
    void setHeight(double height);

    int age() const;
    void setAge(int age);

    bool isMale() const;
    void setIsMale(bool isMale);

    Goal goal() const;
    void setGoal(Goal goal);

    void read(const QJsonObject &obj);
    void write(QJsonObject &obj) const;

    static QString goalToString(Goal goal);
    static Goal goalFromString(const QString &str);

private:
    QString m_name;
    double m_weight;   // kg
    double m_height;   // cm
    int m_age;         // years
    bool m_isMale;
    Goal m_goal;
};

#endif // USER_H
