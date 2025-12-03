#ifndef PROGRESSTRACKER_H
#define PROGRESSTRACKER_H

#include <QObject>
#include <QDate>
#include <QMap>

#include "diarymodel.h"

class ProgressTracker : public QObject, public IDiaryObserver
{
    Q_OBJECT
public:
    explicit ProgressTracker(DiaryModel *model, QObject *parent = nullptr);
    ~ProgressTracker() override;

    void onDiaryChanged() override;

    const QMap<QDate, double> &dailyIntake() const { return m_dailyIntake; }
    const QMap<QDate, double> &dailyBurned() const { return m_dailyBurned; }
    const QMap<QDate, double> &dailyBalance() const { return m_dailyBalance; }

signals:
    void progressUpdated();

private:
    void recompute();

    DiaryModel *m_model;
    QMap<QDate, double> m_dailyIntake;
    QMap<QDate, double> m_dailyBurned;
    QMap<QDate, double> m_dailyBalance;
};

#endif 
