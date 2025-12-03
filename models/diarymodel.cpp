#include "diarymodel.h"

#include <algorithm>

void DiaryModel::addObserver(IDiaryObserver *observer)
{
    if (std::find(m_observers.begin(), m_observers.end(), observer) == m_observers.end()) {
        m_observers.push_back(observer);
    }
}

void DiaryModel::removeObserver(IDiaryObserver *observer)
{
    auto it = std::remove(m_observers.begin(), m_observers.end(), observer);
    m_observers.erase(it, m_observers.end());
}

void DiaryModel::addMeal(const Meal &meal)
{
    m_meals.push_back(meal);
    notifyObservers();
}

void DiaryModel::addWorkout(const Workout &workout)
{
    m_workouts.push_back(workout);
    notifyObservers();
}

const std::vector<Meal> &DiaryModel::meals() const
{
    return m_meals;
}

const std::vector<Workout> &DiaryModel::workouts() const
{
    return m_workouts;
}

std::vector<Meal> DiaryModel::mealsForDate(const QDate &date) const
{
    std::vector<Meal> result;
    for (const auto &m : m_meals) {
        if (m.dateTime().date() == date)
            result.push_back(m);
    }
    return result;
}

std::vector<Workout> DiaryModel::workoutsForDate(const QDate &date) const
{
    std::vector<Workout> result;
    for (const auto &w : m_workouts) {
        if (w.dateTime().date() == date)
            result.push_back(w);
    }
    return result;
}

double DiaryModel::totalMealCalories(const QDate &date) const
{
    double sum = 0.0;
    for (const auto &m : m_meals) {
        if (m.dateTime().date() == date)
            sum += m.calories();
    }
    return sum;
}

double DiaryModel::totalWorkoutCalories(const QDate &date) const
{
    double sum = 0.0;
    for (const auto &w : m_workouts) {
        if (w.dateTime().date() == date)
            sum += w.burnedCalories();
    }
    return sum;
}

double DiaryModel::dailyBalance(const QDate &date) const
{
    return totalMealCalories(date) - totalWorkoutCalories(date);
}

void DiaryModel::clear()
{
    m_meals.clear();
    m_workouts.clear();
    notifyObservers();
}

void DiaryModel::notifyObservers()
{
    for (auto *o : m_observers) {
        if (o)
            o->onDiaryChanged();
    }
}
