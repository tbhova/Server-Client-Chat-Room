include(../gtest_dependency.pri)

TEMPLATE = app
CONFIG += console c++11
CONFIG -= app_bundle
CONFIG += thread

QT += core testlib

HEADERS += \     
    $$files(../../../clientSrc/*.h) \
    $$files(../../../serverSrc/*.h) \
    messageparsetest.h

SOURCES +=     \
    main.cpp

INCLUDEPATH += ../../../clientSrc
INCLUDEPATH += ../../../serverSrc
