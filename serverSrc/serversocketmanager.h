#ifndef SERVERSOCKETMANAGER_H
#define SERVERSOCKETMANAGER_H

#include <QObject>

class ServerSocketManager : public QObject {
    Q_OBJECT
public:
    explicit ServerSocketManager(QObject *parent = 0);

signals:

public slots:
};

#endif // SERVERSOCKETMANAGER_H
