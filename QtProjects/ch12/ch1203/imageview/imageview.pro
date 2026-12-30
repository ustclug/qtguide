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
    comboboxaction.cpp \
    dockwidgetfileattribute.cpp \
    dockwidgetthumb.cpp \
    dockwidgetresizeimg.cpp \
    dockwidgetsetdpi.cpp

HEADERS  += imageviewmainwindow.h \
    centrallabel.h \
    comboboxaction.h \
    dockwidgetfileattribute.h \
    dockwidgetthumb.h \
    dockwidgetresizeimg.h \
    dockwidgetsetdpi.h

FORMS    += imageviewmainwindow.ui \
    dockwidgetfileattribute.ui \
    dockwidgetthumb.ui \
    dockwidgetresizeimg.ui \
    dockwidgetsetdpi.ui

RESOURCES += \
    icons.qrc
