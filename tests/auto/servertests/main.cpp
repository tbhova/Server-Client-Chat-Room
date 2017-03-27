#include "messageparser.cpp"
#include "server.cpp"
#include "serversocketmanager.cpp"

#include "messageparsetest.h"

#include <gtest/gtest.h>

int main(int argc, char *argv[]) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
