TARGET = ut_avatarcopy
TEMPLATE = app
CONFIG += test
QT -= gui
QT += testlib

INCLUDEPATH += $$PWD/../../plugins/telepathy
HEADERS += $$PWD/../../plugins/telepathy/cdtpavatarcopy.h
SOURCES += test-avatarcopy.cpp \
    $$PWD/../../plugins/telepathy/cdtpavatarcopy.cpp

target.path = /opt/tests/contactsd
INSTALLS += target
