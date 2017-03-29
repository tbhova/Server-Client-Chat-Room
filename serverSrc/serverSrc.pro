QT += core

CONFIG += console
CONFIG -= app_bundle

TEMPLATE = app

TARGET = ServerProgram

SOURCES += \
    servermain.cpp \
    messageparser.cpp \
    server.cpp \
    serversocketmanager.cpp

HEADERS += \
    messageparser.h \
    server.h \
    serversocketmanager.h \
    socketmanager.hpp \
    clientsocket.h
