#include <iostream>

#include "client.h"

int main(int , char **) {
    std::cout << "Hello World from client!\n";

    Client client;
    client.run();

    return 0;
}
