QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++20

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    contentinfo.cpp \
    editstate.cpp \
    episode.cpp \
    episodeeditdialog.cpp \
    episodeinlineeditor.cpp \
    jsonserializer.cpp \
    main.cpp \
    mainwindow.cpp \
    media.cpp \
    mediamanager.cpp \
    movie.cpp \
    movieeditdialog.cpp \
    movieinlineeditor.cpp \
    moviemanager.cpp \
    person.cpp \
    season.cpp \
    seasoneditdialog.cpp \
    seasoninlineeditor.cpp \
    serie.cpp \
    serieeditdialog.cpp \
    serieinlineeditor.cpp \
    seriemanager.cpp \
    userreview.cpp

HEADERS += \
    contentinfo.h \
    editstate.h \
    episode.h \
    episodeeditdialog.h \
    episodeinlineeditor.h \
    jsonserializer.h \
    mainwindow.h \
    media.h \
    mediaeditorinterface.h \
    mediamanager.h \
    movie.h \
    movieeditdialog.h \
    movieinlineeditor.h \
    moviemanager.h \
    person.h \
    season.h \
    seasoneditdialog.h \
    seasoninlineeditor.h \
    serie.h \
    serieeditdialog.h \
    serieinlineeditor.h \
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
