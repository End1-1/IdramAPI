QT += core network gui widgets

CONFIG += c++17

DEFINES += QT_DEPRECATED_WARNINGS

INCLUDEPATH += $$PWD

HEADERS += \
    $$PWD/QProgressIndicator.h \
    $$PWD/ndataprovider.h \
    $$PWD/ninterface.h \
    $$PWD/nloadingdlg.h \
    $$PWD/idram.h

SOURCES += \
    $$PWD/QProgressIndicator.cpp \
    $$PWD/ndataprovider.cpp \
    $$PWD/ninterface.cpp \
    $$PWD/nloadingdlg.cpp \
    $$PWD/idram.cpp

FORMS += \
    $$PWD/nloadingdlg.ui

