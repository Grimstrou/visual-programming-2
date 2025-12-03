#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QDate>

#include "models/diarymodel.h"
#include "models/progresstracker.h"
#include "models/caloriecounter.h"
#include "models/user.h"
#include "models/recommendationengine.h"

class QTabWidget;
class QTableWidget;
class QDateEdit;
class QLineEdit;
class QDoubleSpinBox;
class QSpinBox;
class QComboBox;
class QLabel;

namespace QtCharts {
class QChartView;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT
public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private slots:
    void addMeal();
    void addWorkout();
    void openUser();
    void saveUser();
    void selectedDateChanged(const QDate &date);
    void settingsChanged();
    void updateProgressView();
    void newUserProfile();

private:
    void setupUi();
    void setupMenus();
    void refreshDiaryView();
    void refreshSettingsFromUser();
    void applySettingsToUser();

    DiaryModel m_diary;
    User m_user;
    ProgressTracker *m_progressTracker;
    CalorieCounter m_calorieCounter;

    QTabWidget *m_tabWidget;

    QWidget *m_diaryTab;
    QTableWidget *m_mealsTable;
    QTableWidget *m_workoutsTable;
    QDateEdit *m_dateEdit;

    QWidget *m_progressTab;
    QTableWidget *m_progressTable;
    QComboBox *m_progressFilterCombo;
    QComboBox *m_periodCombo;
    QtCharts::QChartView *m_chartView;
    QLabel *m_recommendationLabel;

    QWidget *m_settingsTab;
    QLineEdit *m_nameEdit;
    QDoubleSpinBox *m_weightSpin;
    QDoubleSpinBox *m_heightSpin;
    QSpinBox *m_ageSpin;
    QComboBox *m_genderCombo;
    QComboBox *m_goalCombo;
    QLabel *m_dailyNormLabel;
    QLabel *m_balanceLabel;

    QString m_currentFilePath;
};

#endif 
