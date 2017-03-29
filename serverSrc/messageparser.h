#ifndef MESSAGEPARSER_H
#define MESSAGEPARSER_H

#include <QObject>

class MessageParser : public QObject {
    Q_OBJECT

public:
    MessageParser();
    void parseMessage(const QString message);
signals:
    void nameChanged(const std::string name);
    void listClients();
    void sendMessage(const std::string client, const std::string message);
    void shutDownAll(const std::string password);
    void broadcastMessage(const std::string message);
    void invalidOption(const std::string option);

private:
    QString getOption(const QString message) const;
    QString getArguments(const QString message) const;
    QString getFirstArgument(const QString message) const;
    QString getRemainingArguments(const QString message) const;
};

#endif // MESSAGEPARSER_H
