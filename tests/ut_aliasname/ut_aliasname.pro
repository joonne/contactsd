TARGET = ut_aliasname
TEMPLATE = app
CONFIG += test link_pkgconfig
QT -= gui
QT += testlib
PKGCONFIG += Qt5Contacts TelepathyQt5 qtcontacts-sqlite-qt5-extensions

INCLUDEPATH += $$PWD/../../plugins/telepathy
HEADERS += $$PWD/../../plugins/telepathy/cdtpaliasname.h \
    $$PWD/../../plugins/telepathy/cdtpchanges.h \
    $$PWD/../../plugins/telepathy/cdtprostercache.h
SOURCES += test-aliasname.cpp \
    $$PWD/../../plugins/telepathy/cdtpaliasname.cpp \
    $$PWD/../../plugins/telepathy/cdtpchanges.cpp

target.path = /opt/tests/contactsd
INSTALLS += target
