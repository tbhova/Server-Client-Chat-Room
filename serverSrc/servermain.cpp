#include <iostream>
#include "server.h"

int main(int , char **) {
    std::cout << "Hello World from server!\n";

    Server server;
    server.run();

    return 0;
}
