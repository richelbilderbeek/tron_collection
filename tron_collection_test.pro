# The tests of the game
# Build and run with: qmake6 tron_collection_test.pro && make && ./tron_collection_test

lessThan(QT_MAJOR_VERSION, 6): error("The Tron Collection needs Qt 6")

QT += core gui widgets
CONFIG += c++17
TARGET = tron_collection_test
TEMPLATE = app

SOURCES += \
    tron_collection_test.cpp \
    qttronaboutdialog.cpp \
    qttronchartdialog.cpp \
    qttroncollectionmenudialog.cpp \
    qttrongamedialog.cpp \
    qttrongraphics.cpp \
    qttronmenudialog.cpp \
    qttronpresskeydialog.cpp \
    qttronselectcolordialog.cpp \
    trongame.cpp

HEADERS += \
    qttronaboutdialog.h \
    qttronchartdialog.h \
    qttroncollectionmenudialog.h \
    qttrondialog.h \
    qttrongamedialog.h \
    qttrongraphics.h \
    qttronmenudialog.h \
    qttronpresskeydialog.h \
    qttronselectcolordialog.h \
    trongame.h

RESOURCES += TronCollection.qrc

QT += testlib
CONFIG += console
CONFIG -= app_bundle
