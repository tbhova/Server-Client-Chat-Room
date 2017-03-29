#ifndef SERVERSOCKETMANAGER_H
#define SERVERSOCKETMANAGER_H

#include <QObject>
#include <QVector>
#include <netinet/in.h>
#include <string>

//#include "serversocket.h"

class ServerSocketManager /*: public QObject*/ {
public:
    explicit ServerSocketManager(/*QObject *parent = 0*/);

    virtual ~ServerSocketManager();

    int acceptNewSocket();
    int getMasterSocket() const { return socketFileDescriptor; }
    static std::string readFromSocket(const int socketFd);
    static bool writeToSocket(const std::string &data, const int socketFd);
    static bool writeToSocket(const QString &data, const int socketFd);

private:
    void monitorSockets();

    struct sockaddr_in serverAddress;
    int socketFileDescriptor = 0;
};

#endif // SERVERSOCKETMANAGER_H
