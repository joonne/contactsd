TARGET = ut_aliasname
TEMPLATE = app
CONFIG += test link_pkgconfig
QT -= gui
QT += testlib
PKGCONFIG += Qt5Contacts

INCLUDEPATH += $$PWD/../../plugins/telepathy
HEADERS += $$PWD/../../plugins/telepathy/cdtpaliasname.h
SOURCES += test-aliasname.cpp \
    $$PWD/../../plugins/telepathy/cdtpaliasname.cpp

target.path = /opt/tests/contactsd
INSTALLS += target
