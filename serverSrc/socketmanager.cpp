#include "socketmanager.h"

SocketManager::SocketManager() {

    fds = new fd_set();
}

SocketManager::~SocketManager() {
    delete fds;
}

int SocketManager::getMaxFd() {
    return 0;
}

void addSocket() {

}
