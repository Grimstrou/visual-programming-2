#include "mainwindow.h"

#include <QTabWidget>
#include <QTableWidget>
#include <QHeaderView>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QWidget>
#include <QToolBar>
#include <QMenuBar>
#include <QStatusBar>
#include <QAction>
#include <QPushButton>
#include <QDateEdit>
#include <QFormLayout>
#include <QLineEdit>
#include <QDoubleSpinBox>
#include <QSpinBox>
#include <QComboBox>
#include <QLabel>
#include <QFileDialog>

#include <QtCharts/QChartView>
#include <QtCharts/QChart>
#include <QtCharts/QLineSeries>
#include <QtCharts/QValueAxis>
#include <QtCharts/QDateTimeAxis>
#include <QPainter>

using namespace QtCharts;

#include "storage/datastorage.h"
#include "ui/addmealdialog.h"
#include "ui/addworkoutdialog.h"
#include "models/recommendationengine.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent),
      m_progressTracker(new ProgressTracker(&m_diary, this))
{
    setupUi();
    setupMenus();

    connect(m_progressTracker, &ProgressTracker::progressUpdated,
            this, &MainWindow::updateProgressView);

    refreshSettingsFromUser();
    selectedDateChanged(QDate::currentDate());
}

MainWindow::~MainWindow() = default;

void MainWindow::setupUi()
{
    m_tabWidget = new QTabWidget(this);
    setCentralWidget(m_tabWidget);

    m_diaryTab = new QWidget(this);
    auto *diaryLayout = new QVBoxLayout(m_diaryTab);

    auto *dateLayout = new QHBoxLayout();
    auto *dateLabel = new QLabel(tr("Дата:"), m_diaryTab);
    m_dateEdit = new QDateEdit(QDate::currentDate(), m_diaryTab);
    m_dateEdit->setCalendarPopup(true);
    dateLayout->addWidget(dateLabel);
    dateLayout->addWidget(m_dateEdit);
    dateLayout->addStretch();
    diaryLayout->addLayout(dateLayout);

    auto *btnLayout = new QHBoxLayout();
    auto *btnAddMeal = new QPushButton(tr("Добавить приём пищи"), m_diaryTab);
    auto *btnAddWorkout = new QPushButton(tr("Добавить тренировку"), m_diaryTab);
    btnLayout->addWidget(btnAddMeal);
    btnLayout->addWidget(btnAddWorkout);
    btnLayout->addStretch();
    diaryLayout->addLayout(btnLayout);

    m_mealsTable = new QTableWidget(0, 3, m_diaryTab);
    m_mealsTable->setHorizontalHeaderLabels({tr("Время"), tr("Описание"), tr("Калории")});
    m_mealsTable->horizontalHeader()->setStretchLastSection(true);

    m_workoutsTable = new QTableWidget(0, 4, m_diaryTab);
    m_workoutsTable->setHorizontalHeaderLabels({tr("Время"), tr("Тип"), tr("Длительность"), tr("Калории")});
    m_workoutsTable->horizontalHeader()->setStretchLastSection(true);

    diaryLayout->addWidget(new QLabel(tr("Приёмы пищи:"), m_diaryTab));
    diaryLayout->addWidget(m_mealsTable);
    diaryLayout->addWidget(new QLabel(tr("Тренировки:"), m_diaryTab));
    diaryLayout->addWidget(m_workoutsTable);

    m_tabWidget->addTab(m_diaryTab, tr("Дневник"));

    connect(btnAddMeal, &QPushButton::clicked, this, &MainWindow::addMeal);
    connect(btnAddWorkout, &QPushButton::clicked, this, &MainWindow::addWorkout);
    connect(m_dateEdit, &QDateEdit::dateChanged, this, &MainWindow::selectedDateChanged);

    m_progressTab = new QWidget(this);
    auto *progressLayout = new QVBoxLayout(m_progressTab);

    auto *filterLayout = new QHBoxLayout();
    auto *filterLabel = new QLabel(tr("Фильтр по цели:"), m_progressTab);
    m_progressFilterCombo = new QComboBox(m_progressTab);
    m_progressFilterCombo->addItems({tr("Все дни"), tr("Похудение"), tr("Набор массы"), tr("Поддержание")});

    auto *periodLabel = new QLabel(tr("Период:"), m_progressTab);
    m_periodCombo = new QComboBox(m_progressTab);
    m_periodCombo->addItems({tr("Все дни"), tr("7 дней"), tr("30 дней"), tr("90 дней")});

    filterLayout->addWidget(filterLabel);
    filterLayout->addWidget(m_progressFilterCombo);
    filterLayout->addSpacing(20);
    filterLayout->addWidget(periodLabel);
    filterLayout->addWidget(m_periodCombo);
    filterLayout->addStretch();
    progressLayout->addLayout(filterLayout);

    m_progressTable = new QTableWidget(0, 3, m_progressTab);
    m_progressTable->setHorizontalHeaderLabels({tr("Дата"), tr("Поступило"), tr("Сожжено")});
    m_progressTable->horizontalHeader()->setStretchLastSection(true);
    progressLayout->addWidget(m_progressTable);

    m_chartView = new QChartView(m_progressTab);
    m_chartView->setRenderHint(QPainter::Antialiasing);
    progressLayout->addWidget(m_chartView);

    m_recommendationLabel = new QLabel(m_progressTab);
    m_recommendationLabel->setWordWrap(true);
    progressLayout->addWidget(m_recommendationLabel);

    m_tabWidget->addTab(m_progressTab, tr("Прогресс"));

    m_settingsTab = new QWidget(this);
    auto *formLayout = new QFormLayout(m_settingsTab);

    m_nameEdit = new QLineEdit(m_settingsTab);
    m_weightSpin = new QDoubleSpinBox(m_settingsTab);
    m_weightSpin->setRange(0.0, 300.0);
    m_weightSpin->setSuffix(" kg");

    m_heightSpin = new QDoubleSpinBox(m_settingsTab);
    m_heightSpin->setRange(0.0, 250.0);
    m_heightSpin->setSuffix(" cm");

    m_ageSpin = new QSpinBox(m_settingsTab);
    m_ageSpin->setRange(0, 120);

    m_genderCombo = new QComboBox(m_settingsTab);
    m_genderCombo->addItems({tr("Мужской"), tr("Женский")});

    m_goalCombo = new QComboBox(m_settingsTab);
    m_goalCombo->addItems({tr("Похудение"), tr("Набор массы"), tr("Поддержание")});

    m_dailyNormLabel = new QLabel(m_settingsTab);
    m_balanceLabel = new QLabel(m_settingsTab);

    formLayout->addRow(tr("Имя:"), m_nameEdit);
    formLayout->addRow(tr("Вес:"), m_weightSpin);
    formLayout->addRow(tr("Рост:"), m_heightSpin);
    formLayout->addRow(tr("Возраст:"), m_ageSpin);
    formLayout->addRow(tr("Пол:"), m_genderCombo);
    formLayout->addRow(tr("Цель:"), m_goalCombo);
    formLayout->addRow(tr("Суточная норма калорий:"), m_dailyNormLabel);
    formLayout->addRow(tr("Баланс за выбранный день:"), m_balanceLabel);

    auto *profileButtonsLayout = new QHBoxLayout();
    auto *newProfileButton = new QPushButton(tr("Новый профиль"), m_settingsTab);
    profileButtonsLayout->addWidget(newProfileButton);
    profileButtonsLayout->addStretch();
    formLayout->addRow(profileButtonsLayout);

    m_tabWidget->addTab(m_settingsTab, tr("Настройки"));

    connect(m_nameEdit, &QLineEdit::editingFinished, this, &MainWindow::settingsChanged);
    connect(m_weightSpin, QOverload<double>::of(&QDoubleSpinBox::valueChanged), this, &MainWindow::settingsChanged);
    connect(m_heightSpin, QOverload<double>::of(&QDoubleSpinBox::valueChanged), this, &MainWindow::settingsChanged);
    connect(m_ageSpin, QOverload<int>::of(&QSpinBox::valueChanged), this, &MainWindow::settingsChanged);
    connect(m_genderCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &MainWindow::settingsChanged);
    connect(m_goalCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &MainWindow::settingsChanged);
    connect(m_progressFilterCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &MainWindow::updateProgressView);
    connect(m_periodCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &MainWindow::updateProgressView);
    connect(newProfileButton, &QPushButton::clicked, this, &MainWindow::newUserProfile);

    statusBar()->showMessage(tr("Готово"));
}

void MainWindow::setupMenus()
{
    auto *fileMenu = menuBar()->addMenu(tr("Файл"));

    auto *openAct = fileMenu->addAction(tr("Открыть дневник..."));
    auto *saveAct = fileMenu->addAction(tr("Сохранить дневник..."));

    connect(openAct, &QAction::triggered, this, &MainWindow::openUser);
    connect(saveAct, &QAction::triggered, this, &MainWindow::saveUser);
}

void MainWindow::addMeal()
{
    AddMealDialog dlg(this);
    if (dlg.exec() == QDialog::Accepted) {
        Meal meal = dlg.meal();
        if (!meal.dateTime().isValid())
            meal.setDateTime(QDateTime(m_dateEdit->date(), QTime::currentTime()));
        m_diary.addMeal(meal);
        refreshDiaryView();
    }
}

void MainWindow::addWorkout()
{
    AddWorkoutDialog dlg(this);
    if (dlg.exec() == QDialog::Accepted) {
        Workout w = dlg.workout();
        if (!w.dateTime().isValid())
            w.setDateTime(QDateTime(m_dateEdit->date(), QTime::currentTime()));
        m_diary.addWorkout(w);
        refreshDiaryView();
    }
}

void MainWindow::openUser()
{
    const QString filePath = QFileDialog::getOpenFileName(this, tr("Открыть дневник"), QString(), tr("JSON files (*.json);;All files (*.*)"));
    if (filePath.isEmpty())
        return;

    if (DataStorage::loadUser(m_user, m_diary, filePath)) {
        m_currentFilePath = filePath;
        refreshSettingsFromUser();
        refreshDiaryView();
        statusBar()->showMessage(tr("Загружен дневник: %1").arg(filePath), 3000);
    }
}

void MainWindow::saveUser()
{
    applySettingsToUser();

    QString filePath = m_currentFilePath;
    if (filePath.isEmpty()) {
        filePath = QFileDialog::getSaveFileName(this, tr("Сохранить дневник"), QString(), tr("JSON files (*.json);;All files (*.*)"));
        if (filePath.isEmpty())
            return;
    }

    if (DataStorage::saveUser(m_user, m_diary, filePath)) {
        m_currentFilePath = filePath;
        statusBar()->showMessage(tr("Сохранено: %1").arg(filePath), 3000);
    }
}

void MainWindow::selectedDateChanged(const QDate &date)
{
    Q_UNUSED(date);
    refreshDiaryView();
}

void MainWindow::settingsChanged()
{
    applySettingsToUser();
    refreshSettingsFromUser();
}

void MainWindow::updateProgressView()
{
    if (!m_progressTracker || !m_progressTable)
        return;

    m_progressTable->setRowCount(0);

    const auto &intake = m_progressTracker->dailyIntake();
    const auto &burned = m_progressTracker->dailyBurned();
    const auto &balanceMap = m_progressTracker->dailyBalance();

    QList<QDate> allDates = intake.keys();
    for (const QDate &d : burned.keys()) {
        if (!allDates.contains(d))
            allDates.append(d);
    }
    std::sort(allDates.begin(), allDates.end());

    int periodIndex = m_periodCombo ? m_periodCombo->currentIndex() : 0;
    int windowDays = 0;
    switch (periodIndex) {
    case 1: windowDays = 7; break;
    case 2: windowDays = 30; break;
    case 3: windowDays = 90; break;
    default: windowDays = 0; 
    }

    QList<QDate> periodDates;
    if (windowDays > 0 && allDates.size() > 0) {
        int start = qMax(0, allDates.size() - windowDays);
        for (int i = start; i < allDates.size(); ++i)
            periodDates.append(allDates.at(i));
    } else {
        periodDates = allDates; 
    }

    int filterIndex = m_progressFilterCombo ? m_progressFilterCombo->currentIndex() : 0;

    QList<QDate> filteredDates;
    for (const QDate &d : periodDates) {
        double bal = balanceMap.value(d, intake.value(d) - burned.value(d));
        bool ok = true;
        const double eps = 50.0;
        switch (filterIndex) {
        case 1: 
            ok = (bal < -eps);
            break;
        case 2: 
            ok = (bal > eps);
            break;
        case 3: 
            ok = (qAbs(bal) <= eps);
            break;
        default:
            ok = true;
        }
        if (ok)
            filteredDates.append(d);
    }

    QList<QDate> drawDates = filteredDates;
    if (drawDates.isEmpty())
        drawDates = periodDates;

    int row = 0;
    m_progressTable->setRowCount(drawDates.size());
    for (const QDate &d : drawDates) {
        m_progressTable->setItem(row, 0, new QTableWidgetItem(d.toString(Qt::ISODate)));
        m_progressTable->setItem(row, 1, new QTableWidgetItem(QString::number(intake.value(d))));
        m_progressTable->setItem(row, 2, new QTableWidgetItem(QString::number(burned.value(d))));
        ++row;
    }

    auto *chart = new QChart();
    auto *intakeSeries = new QLineSeries();
    intakeSeries->setName(tr("Поступило"));
    auto *burnedSeries = new QLineSeries();
    burnedSeries->setName(tr("Сожжено"));

    if (!drawDates.isEmpty()) {
        double minY = 0.0;
        double maxY = 0.0;

        for (int i = 0; i < drawDates.size(); ++i) {
            const QDate &d = drawDates[i];
            double inVal = intake.value(d);
            double outVal = burned.value(d);

            QDateTime dt(d);
            qint64 x = dt.toMSecsSinceEpoch();

            intakeSeries->append(x, inVal);
            burnedSeries->append(x, outVal);

            if (i == 0) {
                minY = qMin(inVal, outVal);
                maxY = qMax(inVal, outVal);
            } else {
                minY = qMin(minY, qMin(inVal, outVal));
                maxY = qMax(maxY, qMax(inVal, outVal));
            }
        }

        chart->addSeries(intakeSeries);
        chart->addSeries(burnedSeries);

        auto *axisX = new QDateTimeAxis();
        axisX->setTitleText(tr("Дата"));
        axisX->setFormat("dd.MM");
        int n = drawDates.size();
        int ticks = qMin(n, 10);
        if (ticks < 2)
            ticks = 2;
        axisX->setTickCount(ticks);

        QDateTime minDt(drawDates.first());
        QDateTime maxDt(drawDates.last());
        if (minDt == maxDt)
            maxDt = maxDt.addDays(1); 
        axisX->setRange(minDt, maxDt);

        auto *axisY = new QValueAxis();
        axisY->setTitleText(tr("Калории"));
        axisY->setLabelFormat("%.0f");
        axisY->setRange(qMax(0.0, minY * 0.9), maxY * 1.1 + 1.0);

        chart->addAxis(axisX, Qt::AlignBottom);
        chart->addAxis(axisY, Qt::AlignLeft);

        intakeSeries->attachAxis(axisX);
        intakeSeries->attachAxis(axisY);
        burnedSeries->attachAxis(axisX);
        burnedSeries->attachAxis(axisY);
    }

    chart->setTitle(tr("Прогресс калорий по дням"));

    if (m_chartView)
        m_chartView->setChart(chart);

    if (m_recommendationLabel) {
        RecommendationEngine engine;
        int adviceDays = windowDays > 0 ? windowDays : drawDates.size();
        if (adviceDays <= 0)
            adviceDays = 7; 
        const QString advice = engine.makeAdvice(m_user, *m_progressTracker, adviceDays);
        m_recommendationLabel->setText(advice);
    }
}

void MainWindow::refreshDiaryView()
{
    const QDate date = m_dateEdit->date();

    const auto meals = m_diary.mealsForDate(date);
    m_mealsTable->setRowCount(meals.size());
    for (int i = 0; i < static_cast<int>(meals.size()); ++i) {
        const Meal &m = meals[i];
        m_mealsTable->setItem(i, 0, new QTableWidgetItem(m.dateTime().time().toString("HH:mm")));
        m_mealsTable->setItem(i, 1, new QTableWidgetItem(m.description()));
        m_mealsTable->setItem(i, 2, new QTableWidgetItem(QString::number(m.calories())));
    }

    const auto workouts = m_diary.workoutsForDate(date);
    m_workoutsTable->setRowCount(workouts.size());
    for (int i = 0; i < static_cast<int>(workouts.size()); ++i) {
        const Workout &w = workouts[i];
        m_workoutsTable->setItem(i, 0, new QTableWidgetItem(w.dateTime().time().toString("HH:mm")));
        m_workoutsTable->setItem(i, 1, new QTableWidgetItem(w.type()));
        m_workoutsTable->setItem(i, 2, new QTableWidgetItem(QString::number(w.durationMinutes())));
        m_workoutsTable->setItem(i, 3, new QTableWidgetItem(QString::number(w.burnedCalories())));
    }

    const double balance = m_diary.dailyBalance(date);
    m_balanceLabel->setText(QString::number(balance));
}

void MainWindow::refreshSettingsFromUser()
{
    m_nameEdit->setText(m_user.name());
    m_weightSpin->setValue(m_user.weight());
    m_heightSpin->setValue(m_user.height());
    m_ageSpin->setValue(m_user.age());
    m_genderCombo->setCurrentIndex(m_user.isMale() ? 0 : 1);

    int goalIndex = 2; 
    if (m_user.goal() == User::Goal::LoseWeight) goalIndex = 0;
    else if (m_user.goal() == User::Goal::GainWeight) goalIndex = 1;
    m_goalCombo->setCurrentIndex(goalIndex);

    m_calorieCounter.updateStrategyForUser(m_user);
    const double norm = m_calorieCounter.dailyNorm(m_user);
    m_dailyNormLabel->setText(QString::number(norm));
}

void MainWindow::applySettingsToUser()
{
    m_user.setName(m_nameEdit->text());
    m_user.setWeight(m_weightSpin->value());
    m_user.setHeight(m_heightSpin->value());
    m_user.setAge(m_ageSpin->value());
    m_user.setIsMale(m_genderCombo->currentIndex() == 0);

    User::Goal goal = User::Goal::Maintain;
    if (m_goalCombo->currentIndex() == 0)
        goal = User::Goal::LoseWeight;
    else if (m_goalCombo->currentIndex() == 1)
        goal = User::Goal::GainWeight;

    m_user.setGoal(goal);

    m_calorieCounter.updateStrategyForUser(m_user);
}

void MainWindow::newUserProfile()
{
    m_user = User();
    m_diary.clear();
    m_currentFilePath.clear();

    refreshSettingsFromUser();
    refreshDiaryView();

    statusBar()->showMessage(tr("Создан новый профиль. Сохраните его в отдельный файл."), 5000);
}
