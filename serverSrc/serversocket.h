#ifndef SERVERSOCKET_H
#define SERVERSOCKET_H

#include <QObject>

class ServerSocket : public QObject {
    Q_OBJECT
public:
    explicit ServerSocket(QObject *parent = 0);

signals:

public slots:

private:
    int socketFileDescriptor = 0;
};

#endif // SERVERSOCKET_H
