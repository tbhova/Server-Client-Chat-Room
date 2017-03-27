#include <sys/select.h>

#include "server.h"
#include "socketmanager.h"

Server::Server() {
    parser = new MessageParser();
    clients = new QMap<QString, ServerSocket*>();
    manager = new SocketManager();

    connect(parser, &MessageParser::nameChanged, this, &Server::nameChanged);
    connect(parser, &MessageParser::listClients, this, &Server::listClients);
    connect(parser, &MessageParser::sendMessage, this, &Server::sendMessage);
    connect(parser, &MessageParser::shutDownAll, this, &Server::shutDownAll);
    connect(parser, &MessageParser::broadcastMessage, this, &Server::broadcastMessage);
    connect(parser, &MessageParser::invalidOption, this, &Server::invalidOption);
}

Server::~Server() {
    delete parser;
    delete clients;
    delete manager;
}

void Server::incomingMessage(const QString message) {
    parser->parseMessage(message);
}

void Server::nameChanged(const QString name) {
#warning handle names with spaces as error?

}

void Server::listClients() {
    QString message = "Clients: ";
    for (QMap<QString, ServerSocket*>::const_iterator it = clients->begin(); it != clients->end(); ++it) {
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
    while (true) {
        fd_set* fds = manager->getFds();
        int maxFd = manager->getMaxFd();
        int numberReady = select(maxFd+1, fds, NULL, NULL, NULL);

        if (numberReady > 0 && FD_ISSET(manager->getMasterSocket(), fds)) {
            numberReady--;
            // accept a new client connection

        }

        for (int fd = 0; fd < maxFd && numberReady > 0; fd++) {
            if (FD_ISSET(fd, fds)) {
                numberReady--;
                // TODO read from fd
            }
        }
    }
}
