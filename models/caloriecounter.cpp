#include "caloriecounter.h"



static double adjustForGoal(double bmr, User::Goal goal)
{
    switch (goal) {
    case User::Goal::LoseWeight:
        return bmr - 300.0; 
    case User::Goal::GainWeight:
        return bmr + 300.0; 
    case User::Goal::Maintain:
    default:
        return bmr;
    }
}

double MaleCalorieStrategy::calculateDailyNorm(const User &user) const
{
    const double w = user.weight();
    const double h = user.height();
    const int age = user.age();
    double bmr = 10.0 * w + 6.25 * h - 5.0 * age + 5.0; 
    return adjustForGoal(bmr, user.goal());
}

double FemaleCalorieStrategy::calculateDailyNorm(const User &user) const
{
    const double w = user.weight();
    const double h = user.height();
    const int age = user.age();
    double bmr = 10.0 * w + 6.25 * h - 5.0 * age - 161.0; 
    return adjustForGoal(bmr, user.goal());
}

CalorieCounter::CalorieCounter()
{
}

void CalorieCounter::updateStrategyForUser(const User &user)
{
    if (user.isMale())
        m_strategy = std::make_unique<MaleCalorieStrategy>();
    else
        m_strategy = std::make_unique<FemaleCalorieStrategy>();
}

double CalorieCounter::dailyNorm(const User &user) const
{
    if (!m_strategy)
        return 0.0;
    return m_strategy->calculateDailyNorm(user);
}
