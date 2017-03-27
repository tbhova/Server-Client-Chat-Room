#include <sys/socket.h>
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>

#include "clientsocketmanager.h"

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

    // Step 3. Connect to server
    if (connect(clientSocketFd, (sockaddr*)(&serverAddress), sizeof(serverAddress)) < 0) {
        perror("connect");
        exit(1);
    }
}
