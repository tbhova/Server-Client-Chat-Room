#include <sys/select.h>
#include <iostream>

#include "server.h"

using namespace std;

Server::Server() {
    parser = new MessageParser();
    manager = new ServerSocketManager();
    FD_ZERO(&fds);

    connect(parser, &MessageParser::nameChanged, this, &Server::nameChanged);
    connect(parser, &MessageParser::listClients, this, &Server::listClients);
    connect(parser, &MessageParser::sendMessage, this, &Server::sendMessage);
    connect(parser, &MessageParser::shutDownAll, this, &Server::shutDownAll);
    connect(parser, &MessageParser::broadcastMessage, this, &Server::broadcastMessage);
    connect(parser, &MessageParser::invalidOption, this, &Server::invalidOption);
}

Server::~Server() {
    delete parser;
    delete manager;
}

void Server::incomingMessage(const QString message) {
    parser->parseMessage(message);
}

void Server::nameChanged(const QString name) {
#warning handle names with spaces as error?
    cout << name.toStdString() << endl;
}

void Server::listClients() {
    QString message = "Clients: ";
    for (QMap<QString, int>::const_iterator it = clients.begin(); it != clients.end(); ++it) {
        message += it.key();
        message += " ,";
    }
    message = message.left(message.size() - 2);
    //TODO socket write message
}

void Server::sendMessage(const QString client, const QString message) {

}

void Server::shutDownAll(const QString password) {
    if (password == shutDownPassword) {
        //TODO broadcast shutdown password
    }
}

void Server::broadcastMessage(const QString message) {

}

void Server::invalidOption(const QString option) {

}

void Server::run() {
    cout << "Server started" << endl;
    while (true) {
        int maxFd = getMaxFd();
        FD_SET(manager->getMasterSocket(), &fds);

        cout << "Waiting on select..." << endl;
        int numberReady = select(maxFd+1, &fds, NULL, NULL, NULL);
        cout << "Some select even occurred..." << endl;

        if (numberReady > 0 && FD_ISSET(manager->getMasterSocket(), &fds)) {
            numberReady--;
            // accept a new client connection
            int newSocket = manager->addSocket();
            QString clientName = manager->readFromSocket(newSocket);
            clients.insert(clientName, newSocket);
            FD_SET(newSocket, &fds);

            // greet the new client
            QString greeting = "Welcome to the chat " + clientName;
            manager->writeToSocket(greeting, newSocket);
        }

        for (int fd = 0; fd < maxFd && numberReady > 0; fd++) {
            if (FD_ISSET(fd, &fds)) {
                numberReady--;
                QString message = manager->readFromSocket(fd);
                parser->parseMessage(message);
                manager->writeToSocket("Received " + message, fd);
            }
        }
    }
}

int Server::getMaxFd() {
    int max = manager->getMasterSocket();
    foreach (int fd, clients) {
        if (fd > max) {
            max = fd;
        }
    }

    return max;
}
