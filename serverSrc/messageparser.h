#ifndef MESSAGEPARSER_H
#define MESSAGEPARSER_H

#include <QObject>

class MessageParser : public QObject {
    Q_OBJECT

public:
    MessageParser();
    void parseMessage(const QString message);
signals:
    void nameChanged(const QString name);
    void listClients();
    void sendMessage(const QString client, const QString message);
    void shutDownAll(const QString password);
    void broadcastMessage(const QString message);
    void invalidOption(const QString option);

private:
    QString getOption(const QString message) const;
    QString getArguments(const QString message) const;
    QString getFirstArgument(const QString message) const;
    QString getRemainingArguments(const QString message) const;
};

#endif // MESSAGEPARSER_H
