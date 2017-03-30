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

    char username[L_cuserid];
    if (cuserid(username) == NULL) {
       perror("cuserid");
       exit(1);
    }
    clientSocket->writeData(username);
    while (true) {
        FD_ZERO (&fds);
        FD_SET(0, &fds); // stdin
        FD_SET(clientSocket->getSocketFd(), &fds);
        int numberReady = select(clientSocket->getSocketFd() + 1, &fds, NULL, NULL, NULL);

        if (FD_ISSET(0, &fds)) {
            numberReady--;
            string data;
            getline(cin, data);
            parseClientInput(data);
        }

        if (FD_ISSET(clientSocket->getSocketFd(), &fds)) {
            numberReady--;
            const string message = clientSocket->readData();
            parseServerOutput(message);
        }

        if (numberReady > 0) {
            perror("select");
            exit(1);
        }
    }
}

void Client::parseClientInput(const string &input) {
    if (input == "/quit") {
        exit(0);
    } else if (input.empty()) {
        return;
    }
    clientSocket->writeData(input);
}

void Client::parseServerOutput(const string &output) {
    if (output == "/shutdown") {
        cout << "Shutting down..." << endl;
        close(clientSocket->getSocketFd());
        exit(0);
    }
    cout << output << endl;
}
