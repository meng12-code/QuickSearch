QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

SOURCES += \
    main.cpp \
    mainwindow.cpp \
    searchengine.cpp \
    presetmanager.cpp \
    settingsdialog.cpp \
    flowlayout.cpp

HEADERS += \
    mainwindow.h \
    searchengine.h \
    presetmanager.h \
    settingsdialog.h \
    flowlayout.h

FORMS +=

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target