#ifndef MESSAGEPARSER_H
#define MESSAGEPARSER_H

#include <QObject>
#include <clientsocket.h>

class MessageParser : public QObject {
    Q_OBJECT

public:
    MessageParser();
    void parseMessage(const QString message, const int client);
signals:
    void nameChanged(const std::string &name, const int client);
    void listClients(const int client);
    void sendMessage(const std::string &recipient, const std::string &message, const int client);
    void shutDownAll(const std::string &password, const int client);
    void broadcastMessage(const std::string &message, const int client);
    void invalidOption(const std::string &option, const int client);

private:
    QString getOption(const QString message) const;
    QString getArguments(const QString message) const;
    QString getFirstArgument(const QString message) const;
    QString getRemainingArguments(const QString message) const;
};

#endif // MESSAGEPARSER_H
