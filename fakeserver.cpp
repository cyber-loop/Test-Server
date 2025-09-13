#include "fakeserver.h"
#include <QTcpSocket>
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>

FakeServer::FakeServer(quint16 port, QObject* parent) : QObject(parent), m_port(port) {}

bool FakeServer::start() {
    connect(&m_server, &QTcpServer::newConnection, this, &FakeServer::handleNewConnection);

    QHostAddress localhost = QHostAddress::LocalHost;
    qInfo("Starting server at %s on port %d",
          qPrintable(localhost.toString()),
          m_port);

    return m_server.listen(localhost, m_port);
}

void FakeServer::stop() {
    m_server.close();
}

void FakeServer::handleNewConnection() {
    while (m_server.hasPendingConnections()) {
        QTcpSocket* sock = m_server.nextPendingConnection();
        connect(sock, &QTcpSocket::readyRead, [sock]() {
            QByteArray req = sock->readAll();
            if (req.startsWith("GET /loggers")) {
                QJsonArray arr;
                auto add = [&](const QString &t, int n, const QString &loc, double temp, double hum, const QString &ts){
                    QJsonObject o;
                    o["type"] = t; o["id"] = n; o["location"] = loc;
                    o["temperature"] = temp; o["humidity"] = hum; o["timestamp"] = ts;
                    arr.append(o);
                };
                add("H1",001,"Cold Storage",5.3,72.5,"2025-09-02T14:12:00Z");
                add("H2",002,"Freezer",-18.2,85.0,"2025-09-02T14:13:00Z");
                add("H1",001,"Cold Storage",6.1,70.0,"2025-09-02T14:14:00Z");
                add("H3",003,"Storage Room",22.0,55.0,"2025-09-02T14:15:00Z");

                QJsonDocument doc(arr);
                QByteArray body = doc.toJson();

                QByteArray response = "HTTP/1.1 200 OK\r\n";
                response += "Content-Type: application/json\r\n";
                response += "Content-Length: " + QByteArray::number(body.size()) + "\r\n";
                response += "Connection: close\r\n\r\n";
                response += body;
                sock->write(response);
            } else {
                QByteArray body = "Not Found";
                QByteArray response = "HTTP/1.1 404 Not Found\r\nContent-Length: " + QByteArray::number(body.size()) + "\r\n\r\n" + body;
                sock->write(response);
            }
            sock->disconnectFromHost();
        });
        connect(sock, &QTcpSocket::disconnected, sock, &QTcpSocket::deleteLater);
    }
}
