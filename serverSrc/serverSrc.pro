QT += core

CONFIG += console
CONFIG -= app_bundle

TEMPLATE = app

TARGET = ServerProgram

SOURCES += \
    servermain.cpp \
    messageparser.cpp

HEADERS += \
    messageparser.h
