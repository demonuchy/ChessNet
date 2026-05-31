#ifndef CLIENT_H
#define CLIENT_H

#include <QObject>
#include <QString>

class Client : public QObject {
    Q_OBJECT
public:
    explicit Client(QObject *parent = nullptr);
    void connect(const QString& host, int port);
private:
    bool m_isConnected;
};

#endif