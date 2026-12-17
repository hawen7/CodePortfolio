#include "tcp_server.h"
#include "frame_log.h"
#include <QTcpSocket>

TcpServer::TcpServer(QObject* parent) : QObject(parent)
{
    connect(&server_, &QTcpServer::newConnection, this, &TcpServer::on_new_connection);
}

bool TcpServer::listen(quint16 port)
{
    if (!server_.listen(QHostAddress::Any, port)) {
        log_line("[srv]", "listen failed: " + server_.errorString());
        return false;
    }
    log_line("[srv]", "listening on " + QString::number(port));
    return true;
}

void TcpServer::on_new_connection()
{
    while (server_.hasPendingConnections()) {
        QTcpSocket* s = server_.nextPendingConnection();
        buffers_.insert(s, QByteArray());
        connect(s, &QTcpSocket::readyRead, this, &TcpServer::on_client_ready_read);
        connect(s, &QTcpSocket::disconnected, this, [this, s] {
            buffers_.remove(s);
            s->deleteLater();
        });
        log_line("[srv]", "client in: " + s->peerAddress().toString());
    }
}

void TcpServer::on_client_ready_read()
{
    auto* s = qobject_cast<QTcpSocket*>(sender());
    if (!s) return;
    QByteArray& buf = buffers_[s];
    buf.append(s->readAll());
    while (buf.size() >= 2) {
        quint16 len = (quint16)((quint8)buf.at(0) << 8 | (quint8)buf.at(1));
        if (buf.size() < 2 + len) break;
        QByteArray payload = buf.mid(2, len);
        buf.remove(0, 2 + len);
        log_line("[srv]", "recv: " + QString::fromUtf8(payload));
        QByteArray echo("echo: " + payload);
        QByteArray out;
        out.append(char(echo.size() >> 8));
        out.append(char(echo.size() & 0xFF));
        out.append(echo);
        s->write(out);
    }
}
