#include "datastorage.h"

#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>

bool DataStorage::saveUser(const User &user,
                           const DiaryModel &diary,
                           const QString &filePath)
{
    QJsonObject root;

    QJsonObject userObj;
    user.write(userObj);
    root["user"] = userObj;

    QJsonArray mealsArray;
    for (const auto &m : diary.meals()) {
        QJsonObject obj;
        m.write(obj);
        mealsArray.append(obj);
    }
    root["meals"] = mealsArray;

    QJsonArray workoutsArray;
    for (const auto &w : diary.workouts()) {
        QJsonObject obj;
        w.write(obj);
        workoutsArray.append(obj);
    }
    root["workouts"] = workoutsArray;

    QJsonDocument doc(root);

    QFile file(filePath);
    if (!file.open(QIODevice::WriteOnly))
        return false;

    file.write(doc.toJson());
    return true;
}

bool DataStorage::loadUser(User &user,
                           DiaryModel &diary,
                           const QString &filePath)
{
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly))
        return false;

    const QByteArray data = file.readAll();
    QJsonParseError err{};
    QJsonDocument doc = QJsonDocument::fromJson(data, &err);
    if (err.error != QJsonParseError::NoError || !doc.isObject())
        return false;

    QJsonObject root = doc.object();

    user.read(root["user"].toObject());

    diary.clear();

    const QJsonArray mealsArray = root["meals"].toArray();
    for (const QJsonValue &v : mealsArray) {
        Meal m;
        m.read(v.toObject());
        diary.addMeal(m);
    }

    const QJsonArray workoutsArray = root["workouts"].toArray();
    for (const QJsonValue &v : workoutsArray) {
        Workout w;
        w.read(v.toObject());
        diary.addWorkout(w);
    }

    return true;
}
