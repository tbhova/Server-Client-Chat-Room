#include <sys/select.h>
#include <iostream>
#include <unistd.h>
#include <QRegularExpression>
#include <sstream>

#include "server.h"

using namespace std;

Server::Server() {
    manager = new ServerSocketManager();
}

Server::~Server() {
    delete manager;
}

void Server::run() {
    cout << "Server started" << endl;
    while (true) {
        FD_ZERO(&fds);
        FD_SET(manager->getMasterSocket(), &fds);
        foreach (const int client, clients) {
            FD_SET(client, &fds);
        }

        const int maxFd = getMaxFd();

        int numberReady = select(maxFd+1, &fds, NULL, NULL, NULL);

        foreach (int fd, clients) {
            if (FD_ISSET(fd, &fds)) {
                numberReady--;
                std::string message = manager->readFromSocket(fd);
                if (message.empty()) {
                    close(fd);
                    removeFromClients(fd);
                    continue;
                }
                const string reply = parseMessage(message);
                writeToClient(reply, fd);
            }
        }

        if (numberReady > 0 && FD_ISSET(manager->getMasterSocket(), &fds)) {
            numberReady--;
            // accept a new client connection
            int newSocket = manager->acceptNewSocket();
            clients.append(newSocket);

            // greet the new client
            writeToClient("Hello! You are connected.", newSocket);
        }

        if (numberReady > 0) {
            perror("select: too many fds ready");
            exit(1);
        }
    }
}

int Server::getMaxFd() {
    int max = manager->getMasterSocket();
    foreach (int client, clients) {
        if (client> max) {
            max = client;
        }
    }

    return max;
}

void Server::removeFromClients(const int socket) {
    close(socket);
    FD_CLR(socket, &fds);
    for (int i = 0; i < clients.size(); i++) {
        if (clients.at(i) == socket) {
            clients.removeAt(i);
            break;
        }
    }
}

void Server::writeToClient(const string &message, const int client) {
    if (!manager->writeToSocket(message, client)) {
        close(client);
        removeFromClients(client);
    }
}

void Server::writeToAll(const string &message) {
    foreach (int client, clients) {
        writeToClient(message, client);
    }
}

string Server::parseMessage(const string &message) {
    unsigned int vowels= 0, consonants = 0, other = 0;

    const QRegularExpression vowelRegex = QRegularExpression("[aeiouAEIOU]");
    const QRegularExpression consonantRegex = QRegularExpression("[b-df-hj-nq-tv-zB-DF-HJ-NQ-TV-Z]");

    for (int i = 0; i < message.size(); i++) {
        if (vowelRegex.match(QString::fromLocal8Bit(&message[i])).hasMatch()) {
            vowels++;
        } else if (consonantRegex.match(QString::fromLocal8Bit(&message[i])).hasMatch()) {
            consonants++;
        } else {
            other++;
        }
    }

    stringstream ss;
    ss << "Vowels: " << vowels << " Consonants: " << consonants << " Other Characters: " << other;
    return ss.str();
}
