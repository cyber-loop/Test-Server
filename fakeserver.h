#ifndef FAKESERVER_H
#define FAKESERVER_H

#include <QTcpServer>
#include <QObject>

class FakeServer : public QObject {
    Q_OBJECT
public:
    explicit FakeServer(quint16 port = 8000, QObject* parent = nullptr);
    bool start();
    void stop();

private slots:
    void handleNewConnection();

private:
    QTcpServer m_server;
    quint16 m_port;
};

#endif // FAKESERVER_H
