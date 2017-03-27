QT += core

CONFIG += console
CONFIG -= app_bundle

TEMPLATE = app

TARGET = ClientProgram

SOURCES += \
    clientmain.cpp \
    client.cpp \
    clientsocketmanager.cpp

HEADERS += \
    client.h \
    clientsocketmanager.h
