#include "serversocket.h"

using namespace std;

ServerSocket::ServerSocket(int socketFD, QObject *parent) : QObject(parent), socketFileDescriptor(socketFD) {

}
