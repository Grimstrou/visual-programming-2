#include "progresstracker.h"

ProgressTracker::ProgressTracker(DiaryModel *model, QObject *parent)
    : QObject(parent), m_model(model)
{
    if (m_model)
        m_model->addObserver(this);
    recompute();
}

ProgressTracker::~ProgressTracker()
{
    if (m_model)
        m_model->removeObserver(this);
}

void ProgressTracker::onDiaryChanged()
{
    recompute();
    emit progressUpdated();
}

void ProgressTracker::recompute()
{
    m_dailyIntake.clear();
    m_dailyBurned.clear();
    m_dailyBalance.clear();

    if (!m_model)
        return;

    for (const auto &meal : m_model->meals()) {
        QDate d = meal.dateTime().date();
        m_dailyIntake[d] += meal.calories();
    }

    for (const auto &w : m_model->workouts()) {
        QDate d = w.dateTime().date();
        m_dailyBurned[d] += w.burnedCalories();
    }

    const auto keys = m_dailyIntake.keys() + m_dailyBurned.keys();
    for (const QDate &d : keys) {
        m_dailyBalance[d] = m_dailyIntake.value(d) - m_dailyBurned.value(d);
    }
}
