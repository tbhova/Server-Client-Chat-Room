#ifndef SOCKETREADWRITE_H
#define SOCKETREADWRITE_H

#include <string>

class SocketManager {
private:
    SocketManager() {}
public:
    static bool writeData(const std::string &data, const int socketFd) {
        const unsigned int size = data.length();

        if (write(socketFd, &size, sizeof(size)) != sizeof(size)) {
            perror("write, socket closed");
            close(socketFd);
            return false;
        }

        char buf[512];

        for (unsigned int bytesWritten = 0; bytesWritten < size; bytesWritten += sizeof(buf)) {
            const int bytesToWrite = sizeof(buf) < size - bytesWritten ? sizeof(buf) : size - bytesWritten;
            strcpy(buf, data.substr(bytesWritten, bytesToWrite).c_str());
            if (write(socketFd, buf, bytesToWrite) != bytesToWrite) {
                perror("write, socket closed");
                close(socketFd);
                return false;
            }
        }
        return true;
    }

    static std::string readData(const int socketFd) {
        std::string data = "";

        char buf[512];

        unsigned int bytesToRead;
        if (read(socketFd, &bytesToRead, sizeof(bytesToRead)) != sizeof(bytesToRead) ) {
            close(socketFd);
            return "";
        }

        for (unsigned int bytesRead = 0; bytesRead < bytesToRead; bytesRead += sizeof(buf)) {
            const unsigned int readSize = bytesToRead - bytesRead < sizeof(buf) ? bytesToRead - bytesRead : sizeof(buf);
            if (read(socketFd, &buf, readSize) != readSize) {
                close(socketFd);
                return "";
            }
            data.append(buf, readSize);
        }

        return data;
    }
};

#endif // SOCKETREADWRITE_H
