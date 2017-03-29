#include "messageparser.h"

#include <QRegularExpression>

MessageParser::MessageParser() {

}

void MessageParser::parseMessage(const QString message, const int client) {
    if (message == NULL || message.isEmpty()) { return; }

    const bool hasSlash = message.at(0) == QChar('/');
    if (!hasSlash) {
        emit broadcastMessage(message.toStdString());
        return;
    }

    const QString option = getOption(message);

    if (option == "name") {
        const QString name = getArguments(message);
#warning maybe need to check for spaces in the name? Or handle in receiving slot
        emit nameChanged(name.toStdString(), client);
        return;
    } else if (option == "who") {
        emit listClients(client);
        return;
    } else if (option == "msg") {
        const QString recipient = getFirstArgument(message),
                privateMessage = getRemainingArguments(message);
        emit sendMessage(recipient.toStdString(), privateMessage.toStdString(), client);
        return;
    } else if (option == "shutdown") {
        const QString password = getArguments(message);
        emit shutDownAll(password.toStdString());
        return;
    } else {
        emit invalidOption("/" + option.toStdString(), client);
        return;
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

QString MessageParser::getArguments(const QString message) const {
    const int index = message.indexOf(QRegularExpression("\\s"), 0);
    if (index < 1) {
        return "";
    }
    return message.right(message.size() - index - 1);
}

QString MessageParser::getFirstArgument(const QString message) const {
    QString arguments = getArguments(message);
    const int index = arguments.indexOf(QRegularExpression("\\s"), 0);
    if (index < 1) {
        return "";
    }
    return arguments.left(index);
}

QString MessageParser::getRemainingArguments(const QString message) const {
    QString arguments = getArguments(message);
    const int index = arguments.indexOf(QRegularExpression("\\s"), 0);
    if (index < 1) {
        return "";
    }
    return message.right(arguments.size() - index - 1);
}
