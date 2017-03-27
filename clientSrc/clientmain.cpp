#include <iostream>
#include "client.h"

int main(int , char **) {
    std::cout << "Hello World from client!" << std::endl;

    Client client;
    client.run();

    return 0;
}
