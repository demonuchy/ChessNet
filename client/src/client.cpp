#include <QDebug>
#include <QString>
#include "client.h"


Client::Client(QObject *parent) : QObject{parent}, m_isConnected{false} {
}


void Client::connect(const QString& host, int port){
    qDebug() << "Attemp connect to host :" << host << ":" << QString::number(port);
    m_isConnected = true;
}