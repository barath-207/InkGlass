#include "instance.h"
#include <QLocalSocket>
#include <QCoreApplication>
#include <QTimer>

Instance::Instance(QObject *parent)
    : QObject(parent), socketName_("inkglass-" + QString::number(qHash(QCoreApplication::applicationDirPath()))) {
    connect(&server_, &QLocalServer::newConnection, this, [this] {
        while (auto *client = server_.nextPendingConnection()) {
            connect(client, &QLocalSocket::readyRead, this, [this, client] {
                const QByteArray message = client->readAll();
                if (message.contains("TOGGLE")) emit toggleRequested();
                client->disconnectFromServer();
                client->deleteLater();
            });
        }
    });
}
bool Instance::acquire() {
    server_.setSocketOptions(QLocalServer::UserAccessOption);
    if (server_.listen(socketName_)) return true;
    QLocalSocket probe;
    probe.connectToServer(socketName_);
    if (probe.waitForConnected(250)) return false;
    QLocalServer::removeServer(socketName_);
    return server_.listen(socketName_);
}
void Instance::sendToggle() {
    QLocalSocket socket;
    socket.connectToServer(socketName_);
    if (socket.waitForConnected(500)) {
        socket.write("TOGGLE");
        socket.flush();
        socket.waitForBytesWritten(500);
    }
}
