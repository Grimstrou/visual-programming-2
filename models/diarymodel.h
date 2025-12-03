#ifndef DIARYMODEL_H
#define DIARYMODEL_H

#include <vector>
#include <QObject>
#include <QDate>

#include "meal.h"
#include "workout.h"

class IDiaryObserver
{
public:
    virtual ~IDiaryObserver() = default;
    virtual void onDiaryChanged() = 0;
};

class DiaryModel
{
public:
    void addObserver(IDiaryObserver *observer);
    void removeObserver(IDiaryObserver *observer);

    void addMeal(const Meal &meal);
    void addWorkout(const Workout &workout);

    const std::vector<Meal> &meals() const;
    const std::vector<Workout> &workouts() const;

    std::vector<Meal> mealsForDate(const QDate &date) const;
    std::vector<Workout> workoutsForDate(const QDate &date) const;

    double totalMealCalories(const QDate &date) const;
    double totalWorkoutCalories(const QDate &date) const;
    double dailyBalance(const QDate &date) const;

    void clear();

private:
    void notifyObservers();

    std::vector<IDiaryObserver *> m_observers;
    std::vector<Meal> m_meals;
    std::vector<Workout> m_workouts;
};

#endif 
