QT += core

CONFIG += console
CONFIG -= app_bundle

TEMPLATE = app

TARGET = ServerProgram

SOURCES += \
    servermain.cpp \
    server.cpp \
    serversocketmanager.cpp

HEADERS += \
    server.h \
    serversocketmanager.h \
    socketmanager.hpp
