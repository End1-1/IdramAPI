QT += core gui network widgets

include ($$PWD\Idram.pri)

TARGET = IdramTestApp

SOURCES += \
    $$PWD/main.cpp \
    testform.cpp

FORMS += \
    testform.ui

HEADERS += \
    testform.h
