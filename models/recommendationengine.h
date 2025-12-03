#ifndef RECOMMENDATIONENGINE_H
#define RECOMMENDATIONENGINE_H

#include <QString>
#include <QDate>

#include "user.h"
#include "progresstracker.h"

class RecommendationEngine
{
public:
    QString makeAdvice(const User &user,
                       const ProgressTracker &tracker,
                       int daysToAnalyze = 7) const;
};

#endif 
