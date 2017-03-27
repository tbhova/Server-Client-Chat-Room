#ifndef SERVERSOCKET_H
#define SERVERSOCKET_H

#include <QObject>
#include <netinet/in.h>

class ServerSocket : public QObject {
    Q_OBJECT
public:
    explicit ServerSocket(int socketFD, QObject *parent = 0);
    virtual ~ServerSocket() {}

    int getSocketFd() { return socketFileDescriptor; }

signals:

public slots:

private:
    int socketFileDescriptor = 0;
};

#endif // SERVERSOCKET_H
