#include <sys/socket.h>
#include <iostream>

#include "serversocket.h"

using namespace std;

ServerSocket::ServerSocket(struct sockaddr_in* serverAddress, QObject *parent) : QObject(parent) {
    socketFileDescriptor = socket(AF_INET, SOCK_STREAM, 0);
    if (socketFileDescriptor == -1) {
        cout << "Could not create new socket \n";
        exit(1);
    }

    bind(socketFileDescriptor, (sockaddr*)(serverAddress), sizeof(*serverAddress));

    listen(socketFileDescriptor, 10);
}
