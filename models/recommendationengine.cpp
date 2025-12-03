#include "recommendationengine.h"

#include <QList>
#include <QtMath>
#include <algorithm>
#include <QObject>

QString RecommendationEngine::makeAdvice(const User &user,
                                         const ProgressTracker &tracker,
                                         int daysToAnalyze) const
{
    const auto &balances = tracker.dailyBalance();
    if (balances.isEmpty())
        return QObject::tr("Пока недостаточно данных для рекомендаций.");

    QList<QDate> dates = balances.keys();
    std::sort(dates.begin(), dates.end());

    int startIndex = qMax(0, dates.size() - daysToAnalyze);
    double sum = 0.0;
    int count = 0;
    for (int i = startIndex; i < dates.size(); ++i) {
        const QDate &d = dates[i];
        sum += balances.value(d);
        ++count;
    }

    if (count == 0)
        return QObject::tr("Пока недостаточно данных для рекомендаций.");

    const double avgBalance = sum / count;

    QString goalStr;
    switch (user.goal()) {
    case User::Goal::LoseWeight:
        goalStr = QObject::tr("похудение");
        break;
    case User::Goal::GainWeight:
        goalStr = QObject::tr("набор массы");
        break;
    case User::Goal::Maintain:
    default:
        goalStr = QObject::tr("поддержание веса");
        break;
    }

    const double threshold = 100.0; 

    if (user.goal() == User::Goal::LoseWeight) {
        if (avgBalance < -threshold)
            return QObject::tr("Ваша средняя калорийность за последние %1 дн. соответствует цели (%2). Продолжайте в том же духе.")
                    .arg(count).arg(goalStr);
        else if (avgBalance > threshold)
            return QObject::tr("За последние %1 дн. у вас профицит калорий. Для %2 попробуйте немного уменьшить калорийность рациона или увеличить активность.")
                    .arg(count).arg(goalStr);
        else
            return QObject::tr("Баланс калорий около нуля. Для более заметного %1 можно слегка увеличить дефицит калорий.")
                    .arg(goalStr);
    }

    if (user.goal() == User::Goal::GainWeight) {
        if (avgBalance > threshold)
            return QObject::tr("Средний профицит калорий поддерживает %1. Продолжайте в том же духе.")
                    .arg(goalStr);
        else if (avgBalance < -threshold)
            return QObject::tr("За последние %1 дн. у вас дефицит калорий. Для %2 попробуйте увеличить калорийность рациона.")
                    .arg(count).arg(goalStr);
        else
            return QObject::tr("Баланс калорий около нуля. Для %1 нужен небольшой профицит калорий.")
                    .arg(goalStr);
    }

    if (qAbs(avgBalance) < threshold)
        return QObject::tr("Ваш средний баланс калорий близок к нулю — это соответствует цели %1.").arg(goalStr);

    if (avgBalance > threshold)
        return QObject::tr("У вас небольшой профицит калорий. Для %1 можно слегка уменьшить калорийность или увеличить активность.")
                .arg(goalStr);

    return QObject::tr("У вас небольшой дефицит калорий. Для %1 можно немного увеличить калорийность рациона.")
            .arg(goalStr);
}
