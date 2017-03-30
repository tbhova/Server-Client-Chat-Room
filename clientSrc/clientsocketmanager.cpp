#include <sys/socket.h>
#include <arpa/inet.h>
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <iostream>

#include "clientsocketmanager.h"
#include "../serverSrc/socketmanager.hpp"

using namespace std;

ClientSocketManager::ClientSocketManager(const string &serverIp) {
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
    serverAddress.sin_addr.s_addr = inet_addr(serverIp.c_str());

    // Step 3. Connect to server
    cout << "Connecting to server..." << endl;
    if (connect(clientSocketFd, (sockaddr*)(&serverAddress), sizeof(serverAddress)) < 0) {
        perror("connect");
        exit(1);
    }
    cout << "Sucessfully connected to server!" << endl;
}

string ClientSocketManager::readData() {
    const string data = SocketManager::readData(clientSocketFd);
    if (data.empty()) {
        cout << "Server has disconnected. Shutting down..." << endl;
        exit(0);
    }
    return data;
}

void ClientSocketManager::writeData(const string &data) {
    if (!SocketManager::writeData(data, clientSocketFd)) {
        perror("write, socket closed");
        exit(1);
    }
}
