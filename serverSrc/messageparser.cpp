#include "messageparser.h"

#include <QRegularExpression>

MessageParser::MessageParser() {

}

void MessageParser::parseMessage(const QString message) {
    if (message == NULL || message.isEmpty()) { return; }

    const bool hasSlash = message.at(0) == QChar('/');
    if (!hasSlash) {
        emit broadcastMessage(message);
        return;
    }

    const QString option = getOption(message);

    if (option == "name") {

    } else if (option == "who") {

    } else if (option == "msg") {

    } else if (option == "quit") {

    } else if (option == "shutdown") {

    } else {
        emit invalidOption("/" + option);
    }
}

QString MessageParser::getOption(const QString message) const {
    if (message.size() < 2) { return ""; }

    const int index = message.indexOf(QRegularExpression("\\s"), 0);
    if (index < 1) {
        return message.right(message.size() - 1);
    }
    return message.mid(1, index-1);
}
