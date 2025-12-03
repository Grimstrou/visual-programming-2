#include "user.h"

User::User()
    : m_weight(0.0), m_height(0.0), m_age(0), m_isMale(true), m_goal(Goal::Maintain)
{
}

const QString &User::name() const { return m_name; }
void User::setName(const QString &name) { m_name = name; }

double User::weight() const { return m_weight; }
void User::setWeight(double weight) { m_weight = weight; }

double User::height() const { return m_height; }
void User::setHeight(double height) { m_height = height; }

int User::age() const { return m_age; }
void User::setAge(int age) { m_age = age; }

bool User::isMale() const { return m_isMale; }
void User::setIsMale(bool isMale) { m_isMale = isMale; }

User::Goal User::goal() const { return m_goal; }
void User::setGoal(User::Goal goal) { m_goal = goal; }

void User::read(const QJsonObject &obj)
{
    if (obj.contains("name"))
        m_name = obj["name"].toString();
    if (obj.contains("weight"))
        m_weight = obj["weight"].toDouble();
    if (obj.contains("height"))
        m_height = obj["height"].toDouble();
    if (obj.contains("age"))
        m_age = obj["age"].toInt();
    if (obj.contains("isMale"))
        m_isMale = obj["isMale"].toBool(true);
    if (obj.contains("goal"))
        m_goal = goalFromString(obj["goal"].toString());
}

void User::write(QJsonObject &obj) const
{
    obj["name"] = m_name;
    obj["weight"] = m_weight;
    obj["height"] = m_height;
    obj["age"] = m_age;
    obj["isMale"] = m_isMale;
    obj["goal"] = goalToString(m_goal);
}

QString User::goalToString(User::Goal goal)
{
    switch (goal) {
    case Goal::LoseWeight: return "lose";
    case Goal::GainWeight: return "gain";
    case Goal::Maintain:   return "maintain";
    }
    return "maintain";
}

User::Goal User::goalFromString(const QString &str)
{
    if (str == "lose") return Goal::LoseWeight;
    if (str == "gain") return Goal::GainWeight;
    return Goal::Maintain;
}
