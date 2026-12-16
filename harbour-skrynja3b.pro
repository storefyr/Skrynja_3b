TARGET = harbour-skrynja3b

CONFIG += sailfishapp

QT += core gui quick qml

SOURCES += src/main.cpp \
    src/acpclient.cpp

HEADERS += src/acpclient.h

OTHER_FILES += qml/skrynja3b.qml \
    qml/cover/CoverPage.qml \
    qml/pages/MainPage.qml \
    qml/pages/SettingsPage.qml \
    rpm/harbour-skrynja3b.spec \
    rpm/harbour-skrynja3b.yaml \
    harbour-skrynja3b.desktop

SAILFISHAPP_ICONS = 86x86

DISTFILES += \
    qml/skrynja3b.qml \
    qml/cover/CoverPage.qml \
    qml/pages/MainPage.qml \
    qml/pages/SettingsPage.qml
