#pragma once
#include <QObject>
#include <QLocalServer>

class Instance final : public QObject {
    Q_OBJECT
public:
    explicit Instance(QObject *parent = nullptr);
    bool acquire();
    void sendToggle();
signals:
    void toggleRequested();
private:
    QLocalServer server_;
    QString socketName_;
};
