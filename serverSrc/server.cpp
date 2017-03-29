#include <sys/select.h>
#include <iostream>
#include <unistd.h>

#include "server.h"

using namespace std;

Server::Server() {
    parser = new MessageParser();
    manager = new ServerSocketManager();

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

void Server::nameChanged(const string name, const int client) {
#warning handle names with spaces as error?
    cout << name << endl;
}

void Server::listClients(const int client) {
    std::string message = "Clients: ";
    foreach (ClientSocket client, clients) {
        message += client.name;
        message += " ,";
    }

    message = message.substr(0, message.size() - 2);

    //TODO socket write message
}

void Server::sendMessage(const string recipient, const string message, const int client) {

}

void Server::shutDownAll(const string password) {
    if (password == shutDownPassword) {
        broadcastMessage("/shutdown");
    }
}

void Server::broadcastMessage(const string message) {

}

void Server::invalidOption(const string option, const int client) {

}

void Server::run() {
    cout << "Server started" << endl;
    while (true) {
        FD_ZERO(&fds);
        FD_SET(manager->getMasterSocket(), &fds);
        foreach (const ClientSocket client, clients) {
            FD_SET(client.socketFd, &fds);
        }

        int maxFd = getMaxFd();

        cout << "Waiting on select..." << endl;
        int numberReady = select(maxFd+1, &fds, NULL, NULL, NULL);
        cout << "Some select even occurred..." << endl;

        if (numberReady > 0 && FD_ISSET(manager->getMasterSocket(), &fds)) {
            numberReady--;
            // accept a new client connection
            int newSocket = manager->addSocket();
            string clientName = manager->readFromSocket(newSocket);
            clients.append(ClientSocket(clientName, newSocket));

            // greet the new client
            std::string greeting = "Welcome to the chat " + clientName;
            if (!manager->writeToSocket(greeting, newSocket)) {
                removeFromClients(newSocket);
            }
        }

        for (int fd = 0; fd <= maxFd && numberReady > 0; fd++) {
            if (FD_ISSET(fd, &fds)) {
                numberReady--;
                std::string message = manager->readFromSocket(fd);
                parser->parseMessage(QString::fromStdString(message), fd);
                if (!manager->writeToSocket("Received " + message, fd)) {
                    removeFromClients(fd);
                }
            }
        }

        if (numberReady > 0) {
            perror("select, too many fds ready");
            exit(1);
        }
    }
}

int Server::getMaxFd() {
    int max = manager->getMasterSocket();
    foreach (const ClientSocket client, clients) {
        if (client.socketFd > max) {
            max = client.socketFd;
        }
    }

    return max;
}

void Server::removeFromClients(const int socket) {
    close(socket);
    FD_CLR(socket, &fds);
    for (int i = 0; i < clients.size(); i++) {
        if (clients.at(i).socketFd == socket) {
            clients.removeAt(i);
            break;
        }
    }
}
