CONFIG -= qt
CONFIG += console
CONFIG -= app_bundle

TEMPLATE = app

TARGET = ClientProgram

SOURCES += \
    inputlistener.cpp \
    clientmain.cpp

HEADERS += \
    inputlistener.h
