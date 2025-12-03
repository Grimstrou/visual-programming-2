QT += core gui widgets charts

CONFIG += c++17
TEMPLATE = app
TARGET = FoodWorkoutDiary

SOURCES += \
    main.cpp \
    models/user.cpp \
    models/meal.cpp \
    models/workout.cpp \
    models/diarymodel.cpp \
    models/progresstracker.cpp \
    models/caloriecounter.cpp \
    models/recommendationengine.cpp \
    storage/datastorage.cpp \
    ui/mainwindow.cpp \
    ui/addmealdialog.cpp \
    ui/addworkoutdialog.cpp \
    ui/userselectiondialog.cpp

HEADERS += \
    models/user.h \
    models/meal.h \
    models/workout.h \
    models/diarymodel.h \
    models/progresstracker.h \
    models/caloriecounter.h \
    models/recommendationengine.h \
    storage/datastorage.h \
    ui/mainwindow.h \
    ui/addmealdialog.h \
    ui/addworkoutdialog.h \
    ui/userselectiondialog.h
