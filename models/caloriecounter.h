#ifndef CALORIECOUNTER_H
#define CALORIECOUNTER_H

#include <memory>
#include "user.h"

class ICalorieStrategy
{
public:
    virtual ~ICalorieStrategy() = default;
    virtual double calculateDailyNorm(const User &user) const = 0;
};

class MaleCalorieStrategy : public ICalorieStrategy
{
public:
    double calculateDailyNorm(const User &user) const override;
};

class FemaleCalorieStrategy : public ICalorieStrategy
{
public:
    double calculateDailyNorm(const User &user) const override;
};

class CalorieCounter
{
public:
    CalorieCounter();

    void updateStrategyForUser(const User &user);
    double dailyNorm(const User &user) const;

private:
    std::unique_ptr<ICalorieStrategy> m_strategy;
};

#endif 
