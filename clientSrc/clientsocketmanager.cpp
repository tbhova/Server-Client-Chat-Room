#include <sys/socket.h>
#include <arpa/inet.h>
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <iostream>

#include "clientsocketmanager.h"

using namespace std;

ClientSocketManager::ClientSocketManager() {
    // Step 1. create the socket
    clientSocketFd = socket(AF_INET, SOCK_STREAM, 0);
    if (clientSocketFd < 0) {
        perror("socket");
        exit(1);
    }

    // Step 2. Set up socket data structure
    memset(&serverAddress, '0', sizeof(serverAddress));

    //TCP IPV4 socket
    serverAddress.sin_family = AF_INET;
    // port 6513
    serverAddress.sin_port = htons(6513);
    // localhost
    serverAddress.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Step 3. Connect to server
    cout << "Connecting to server..." << endl;
    if (connect(clientSocketFd, (sockaddr*)(&serverAddress), sizeof(serverAddress)) < 0) {
        perror("connect");
        exit(1);
    }
    cout << "Sucessfully connected to server..." << endl;
}

string ClientSocketManager::readData() {
    string data = "";

    char buf[512];

    int bytes;
    while ((bytes = read(clientSocketFd, &buf, sizeof(buf))) > 0) {
        data.append(buf, bytes);
    }

    return data;
}

void ClientSocketManager::writeData(const string data) {
    const int size = data.size();
    char buf[512];

    for (int bytesWritten = 0; bytesWritten < size; bytesWritten += sizeof(buf)) {
        const int bytesToWrite = sizeof(buf) < size ? sizeof(buf) : size;
        strcpy(buf, data.substr(bytesWritten, bytesToWrite).c_str());
        if (write(clientSocketFd, buf, bytesToWrite) != bytesToWrite) {
            perror("write");
            exit(1);
        }
    }
}
