# The Tron Collection: Classic Tron and Super Tron
# Build with: qmake6 && make

lessThan(QT_MAJOR_VERSION, 6): error("The Tron Collection needs Qt 6")

QT += core gui widgets
CONFIG += c++17
TARGET = tron_collection
TEMPLATE = app

SOURCES += \
    main.cpp \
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
