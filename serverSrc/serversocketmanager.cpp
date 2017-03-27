#include <sys/socket.h>
#include <stdio.h>
#include <unistd.h>
#include <iostream>

#include "serversocketmanager.h"

using namespace std;

ServerSocketManager::ServerSocketManager(/*QObject *parent = 0*/) {
    // Step 1. create master socket
    socketFileDescriptor = socket(AF_INET, SOCK_STREAM, 0);
    if (socketFileDescriptor == -1) {
        perror("socket");
        exit(1);
    }

    // Step 1.5 Set the socket to accept multiple connections
    int socketOption = 1;
    if (setsockopt(socketFileDescriptor, SOL_SOCKET, SO_REUSEADDR, (char*)&socketOption, sizeof(socketOption)) < 0) {
        perror("setsockopt");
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
}

ServerSocketManager::~ServerSocketManager() {

}

int ServerSocketManager::addSocket() {
    int addressLength = sizeof(serverAddress);
    int socketFd = accept(socketFileDescriptor, (sockaddr*)(&serverAddress), (socklen_t*)(&addressLength));
    if (socketFd < 0) {
        perror("accept");
        exit(1);
    }

    return socketFd;
}

QString ServerSocketManager::readFromSocket(const int socketFd) const {
    QString data = "";
    char buf[512];

    int bytes;
    while ((bytes = read(socketFd, &buf, sizeof(buf))) > 0) {
        cout << "Read once" << endl;
        QString dataRead = QString::fromLocal8Bit(buf, bytes);
        data.append(dataRead);
    }

    return data;
}

void ServerSocketManager::writeToSocket(const QString data, const int socketFd) const {
    const int size = data.size();
    char buf[512];

    for (int bytesWritten = 0; bytesWritten < size; bytesWritten += sizeof(buf)) {
        const int bytesToWrite = sizeof(buf) < size ? sizeof(buf) : size;
        strcpy(buf, data.mid(bytesWritten, bytesToWrite).toStdString().c_str());
        if (write(socketFd, buf, bytesToWrite) != bytesToWrite) {
            perror("write");
            exit(1);
        }
    }
}
