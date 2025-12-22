QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++20

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    contentinfo.cpp \
    episode.cpp \
    episodeeditdialog.cpp \
    jsonserializer.cpp \
    main.cpp \
    mainwindow.cpp \
    media.cpp \
    mediamanager.cpp \
    movie.cpp \
    movieeditdialog.cpp \
    moviemanager.cpp \
    person.cpp \
    season.cpp \
    seasoneditdialog.cpp \
    serie.cpp \
    serieeditdialog.cpp \
    seriemanager.cpp \
    userreview.cpp

HEADERS += \
    contentinfo.h \
    episode.h \
    episodeeditdialog.h \
    jsonserializer.h \
    mainwindow.h \
    media.h \
    mediamanager.h \
    movie.h \
    movieeditdialog.h \
    moviemanager.h \
    person.h \
    season.h \
    seasoneditdialog.h \
    serie.h \
    serieeditdialog.h \
    seriemanager.h \
    userreview.h

FORMS += \
    mainwindow.ui

# Enable all warnings
QMAKE_CXXFLAGS += -Wall -Wextra

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
