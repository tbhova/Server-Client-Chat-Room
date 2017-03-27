#ifndef SERVERSOCKETMANAGER_H
#define SERVERSOCKETMANAGER_H

#include <QObject>
#include <QVector>
#include <netinet/in.h>

#include "serversocket.h"

class ServerSocketManager /*: public QObject*/ {
public:
    // sorry this is in the header, but it wasn't building otherwise.
    explicit ServerSocketManager(/*QObject *parent = 0*/) {
        // Step 1. create master socket
        socketFileDescriptor = socket(AF_INET, SOCK_STREAM, 0);
        if (socketFileDescriptor == -1) {
            perror("socket");
            exit(1);
        }


        // Step 2. initialize the serverAddress struct
        memset(&serverAddress, '0', sizeof(serverAddress));

        //TCP IPV4 socket
        serverAddress.sin_family = AF_INET;

        //Any incoming IP address for the server
        serverAddress.sin_addr.s_addr = htonl(INADDR_ANY);

        serverAddress.sin_port = htons(6513);


        // Step 3. bind socket and socket data struct
        if (bind(socketFileDescriptor, (sockaddr*)(&serverAddress), sizeof(serverAddress)) < 0 ) {
            perror("bind");
            exit(1);
        }


        // Step 4. establish and set wait queue to 10 pending connections
        listen(socketFileDescriptor, 10);


        fds = new fd_set();
    }

    virtual ~ServerSocketManager() {
//        foreach (ServerSocket* socket, clientSockets) {
//            delete socket;
//        }
        delete fds;
    }

    fd_set* getFds() { return fds; }

    int getMaxFd();

    void addSocket();

    int getMasterSocket() const { return socketFileDescriptor; }

private:
    void monitorSockets();

    QVector<int> clientSockets;
    struct sockaddr_in serverAddress;
    fd_set* fds;
    int socketFileDescriptor = 0;
};

#endif // SERVERSOCKETMANAGER_H
