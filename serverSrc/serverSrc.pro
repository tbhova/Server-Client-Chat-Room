QT += core

CONFIG += console
CONFIG -= app_bundle

TEMPLATE = app

TARGET = ServerProgram

SOURCES += \
    servermain.cpp \
    messageparser.cpp \
    server.cpp \
    serversocketmanager.cpp \
    serversocket.cpp \
    socketmanager.cpp

HEADERS += \
    messageparser.h \
    server.h \
    serversocketmanager.h \
    serversocket.h \
    socketmanager.h
