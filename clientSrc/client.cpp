#include <sys/select.h>
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <iostream>

#include "client.h"

using namespace std;

Client::Client() {
    clientSocket = new ClientSocketManager();
}

Client::~Client() {
    delete clientSocket;
}

void Client::run() {
    fd_set fds;

    char username[L_cuserid];
    if (cuserid(username) == NULL) {
       perror("cuserid");
       exit(1);
    }
    clientSocket->writeData(string("/name ") + username);
    while (true) {
        FD_ZERO (&fds);
        FD_SET(0, &fds); //STD in
        FD_SET(clientSocket->getSocketFd(), &fds);
        int numberReady = select(clientSocket->getSocketFd() + 1, &fds, NULL, NULL, NULL);

        if (FD_ISSET(0, &fds)) {
            numberReady--;
            string data;
            cin >> data;
            cout << "Client echo: " << data << endl;
            parseInput(data);
        }

        if (FD_ISSET(clientSocket->getSocketFd(), &fds)) {
            numberReady--;
            const string data = clientSocket->readData();
            cout << data << endl;
        }

        if (numberReady > 0) {
            perror("select");
            exit(1);
        }
    }
}

void Client::parseInput(string input) {
    if (input == "/quit") {
        exit(0);
    }
    clientSocket->writeData(input);
}
