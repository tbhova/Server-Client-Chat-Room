#include <iostream>
#include "server.h"

int main(int , char **) {
    std::cout << "Hello World from server!" << std::endl;

    Server server;
    server.run();

    return 0;
}
