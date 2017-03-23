#include <netinet/in.h>

#include "serversocketmanager.h"

ServerSocketManager::ServerSocketManager(QObject *parent) : QObject(parent) {
    //initialize the serverAddress struct
    memset(&serverAddress, '0', sizeof(serverAddress));

    //TCP IPV4 socket
    serverAddress.sin_family = AF_INET;

    //Any incoming IP address for the server
    serverAddress.sin_addr.s_addr = htonl(INADDR_ANY);

    serverAddress.sin_port = htons(6513);
}
