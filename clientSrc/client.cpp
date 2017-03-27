#include <sys/select.h>
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>

#include "client.h"

Client::Client() {
    clientSocket = new ClientSocketManager();
}

Client::~Client() {
    delete clientSocket;
}

void Client::run() {
    fd_set fds;
    FD_SET(1, &fds);
    FD_SET(clientSocket->getSocketFd(), &fds);
    while (true) {
        int numberReady = select(clientSocket->getSocketFd(), &fds, NULL, NULL, NULL);

        if (FD_ISSET(1, &fds)) {

            numberReady--;
        }


        if (numberReady > 0) {
            perror("select");
            exit(1);
        }
    }
}
