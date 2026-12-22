#-------------------------------------------------
#
# Project created by QtCreator 2026-11-23T15:19:54
#
#-------------------------------------------------

QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

TARGET = imageview
TEMPLATE = app


SOURCES += main.cpp\
        imageviewmainwindow.cpp \
    centrallabel.cpp \
    comboboxaction.cpp

HEADERS  += imageviewmainwindow.h \
    centrallabel.h \
    comboboxaction.h

FORMS    += imageviewmainwindow.ui

RESOURCES += \
    icons.qrc
