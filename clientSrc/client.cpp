#include <sys/select.h>
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <iostream>

#include "client.h"

using namespace std;

Client::Client() {
    cout << "Enter the server's IP address" << endl;
    string serverIp;
    getline(cin, serverIp);
    clientSocket = new ClientSocketManager(serverIp);
}

Client::~Client() {

}

void Client::run() {
    fd_set fds;

    while (true) {
        FD_ZERO (&fds);
        FD_SET(0, &fds); // stdin
        FD_SET(clientSocket->getSocketFd(), &fds);
        int numberReady = select(clientSocket->getSocketFd() + 1, &fds, NULL, NULL, NULL);

        if (FD_ISSET(0, &fds)) {
            numberReady--;
            string data;
            getline(cin, data);
            clientSocket->writeData(data);
        }

        if (FD_ISSET(clientSocket->getSocketFd(), &fds)) {
            numberReady--;
            const string message = clientSocket->readData();
            cout << message << endl;
        }

        if (numberReady > 0) {
            perror("select");
            exit(1);
        }
    }
}
