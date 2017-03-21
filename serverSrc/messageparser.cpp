#include "messageparser.h"

MessageParser::MessageParser() {

}

void MessageParser::parseMessage(const QString message) {
    if (message == NULL || message.isEmpty()) { return; }

    const bool hasSlash = message.at(0) == QChar('/');
    if (!hasSlash) {
        emit broadcastMessage(message);
        return;
    }
}
