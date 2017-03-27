#ifndef SERVERSOCKETMANAGER_H
#define SERVERSOCKETMANAGER_H

#include <QObject>
#include <QVector>
#include <netinet/in.h>

//#include "serversocket.h"

class ServerSocketManager /*: public QObject*/ {
public:
    explicit ServerSocketManager(/*QObject *parent = 0*/);

    virtual ~ServerSocketManager();

    int addSocket();
    int getMasterSocket() const { return socketFileDescriptor; }
    QString readFromSocket(const int socketFd) const;
    void writeToSocket(const QString data, const int socketFd) const;

private:
    void monitorSockets();

    struct sockaddr_in serverAddress;
    int socketFileDescriptor = 0;
};

#endif // SERVERSOCKETMANAGER_H
