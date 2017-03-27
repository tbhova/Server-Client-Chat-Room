#ifndef SOCKETMANAGER_H
#define SOCKETMANAGER_H

#include <netinet/in.h>

#include <QVector>

class SocketManager
{
public:
    SocketManager();
    virtual ~SocketManager();

    fd_set* getFds() { return fds; }

    int getMaxFd();
    void addSocket();
    int getMasterSocket() const { return socketFileDescriptor; }

private:
    QVector<int> clientSockets;
    struct sockaddr_in serverAddress;
    fd_set* fds;
    int socketFileDescriptor = 0;
};

#endif // SOCKETMANAGER_H
