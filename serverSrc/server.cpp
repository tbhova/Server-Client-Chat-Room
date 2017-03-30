#include <sys/select.h>
#include <iostream>
#include <unistd.h>
#include <QRegularExpression>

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

void Server::nameChanged(const string &name, const int client) {
    const QString trimmedName = QString::fromStdString(name).trimmed();
    if (trimmedName.indexOf(QRegularExpression("\\s"), 0) >= 0) {
        writeToClient("Error changing name to \"" + trimmedName.toStdString() + "\" because it contains a whitespace character", client);
        return;
    }

    if (findClientByName(trimmedName.toStdString()) >= 0) {
        writeToClient("Cannot change name to \"" + trimmedName.toStdString() + "\" because it is already taken", client);
        return;
    }

    for (int i = 0; i < clients.size(); i++) {
        if (clients[i].socketFd == client) {
            clients[i].name = trimmedName.toStdString();
            writeToClient("Updated name to " + trimmedName.toStdString(), client);
            return;
        }
    }
    writeToClient("Error updating name", client);
}

void Server::listClients(const int client) {
    std::string message = "Clients: ";
    foreach (ClientSocket client, clients) {
        message += client.name;
        message += ", ";
    }

    message = message.substr(0, message.size() - 2);

    writeToClient(message, client);
}

void Server::sendMessage(const string &recipient, const string &message, const int client) {
    const int recipientSocket = findClientByName(recipient);
    if (recipientSocket < 0) {
        writeToClient("Could not find user " + recipient, client);
        return;
    }

    const string clientName = findClientBySocket(client);
    if (clientName.empty()) {
        cout << "Send private message: Could not find client with socket fd " << client << endl;
    }

    writeToClient("Private message from user: " + clientName + ": " + message, recipientSocket);
}

void Server::shutDownAll(const string &password, const int client) {
    if (password == shutDownPassword) {
        writeToAll("/shutdown");
        cout << "Shutting down..." << endl;
        exit(0);
    } else {
        writeToClient("Invalid password", client);
    }
}

void Server::broadcastMessage(const string &message, const int client) {
    string writeMessage = "";
    foreach (ClientSocket clientSocket, clients) {
        if (clientSocket.socketFd == client) {
            writeMessage += clientSocket.name + ": ";
            break;
        }
    }
    if (writeMessage.empty()) {
        cout << "Client with socketFd " << client << " not found" << endl;
    }
    writeMessage += message;
    writeToAll(writeMessage);
}

void Server::invalidOption(const string &option, const int client) {
    writeToClient("Invalid option: \"" + option + "\"", client);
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
            int newSocket = manager->acceptNewSocket();
            string clientName = manager->readFromSocket(newSocket);

            // check for duplicate username
            if (findClientByName(clientName) >= 0) {
                const string oldClientName = clientName;
                for (int i = 2; ; i++) {
                    if (findClientByName(clientName + to_string(i)) < 0) {
                        clientName += to_string(i);
                        break;
                    }
                }
                writeToClient("The user name " + oldClientName + " was already taken. Your username will be " + clientName, newSocket);
            }

            clients.append(ClientSocket(clientName, newSocket));

            // greet the new client
            writeToClient("Welcome to the chat " + clientName, newSocket);
        }

        for (int fd = 0; fd <= maxFd && numberReady > 0; fd++) {
            if (FD_ISSET(fd, &fds)) {
                numberReady--;
                std::string message = manager->readFromSocket(fd);
                if (message.empty()) {
                    close(fd);
                    removeFromClients(fd);
                    continue;
                }
                parser->parseMessage(QString::fromStdString(message), fd);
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

void Server::writeToClient(const string &message, const ClientSocket &client) {
    writeToClient(message, client.socketFd);
}

void Server::writeToClient(const string &message, const int client) {
    if (!manager->writeToSocket(message, client)) {
        close(client);
        removeFromClients(client);
    }
}

void Server::writeToAll(const string &message) {
    foreach (ClientSocket client, clients) {
        writeToClient(message, client.socketFd);
    }
}

string Server::findClientBySocket(const int socket) const {
    foreach (ClientSocket client, clients) {
        if (client.socketFd == socket) {
            return client.name;
        }
    }
    return "";
}

int Server::findClientByName(const string &name) const {
    foreach (ClientSocket client, clients) {
        if (client.name == name) {
            return client.socketFd;
        }
    }
    return -1;
}
