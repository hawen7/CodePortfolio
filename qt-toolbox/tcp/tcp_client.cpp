#include "tcp_client.h"
#include "frame_log.h"
#include <QTimer>

TcpClient::TcpClient(QObject* parent) : QObject(parent)
{
    connect(&socket_, &QTcpSocket::connected, this, &TcpClient::on_connected);
    connect(&socket_, &QTcpSocket::readyRead, this, &TcpClient::on_ready_read);
    connect(&socket_, &QTcpSocket::disconnected, this, &TcpClient::on_disconnected);
}

void TcpClient::connect_to(const QString& host, quint16 port)
{
    log_line("[tcp]", "connecting " + host + ":" + QString::number(port));
    socket_.connectToHost(host, port);
}

void TcpClient::send_frame(const QByteArray& payload)
{
    if (socket_.state() != QAbstractSocket::ConnectedState) return;
    QByteArray frame;
    quint16 len = (quint16)payload.size();
    frame.append(char(len >> 8));
    frame.append(char(len & 0xFF));
    frame.append(payload);
    socket_.write(frame);
    socket_.flush();
    log_line("[tcp]", "sent " + QString::number(len) + " bytes");
}

void TcpClient::on_connected()
{
    retry_ = 0;
    log_line("[tcp]", "connected");
    send_frame(QByteArray("hello from qt client"));
}

/* 长度前缀拆帧：粘包时循环取，半包时留着等下一次 readyRead */
void TcpClient::on_ready_read()
{
    rx_buf_.append(socket_.readAll());
    parse_frames();
}

void TcpClient::parse_frames()
{
    while (rx_buf_.size() >= 2) {
        quint16 len = (quint16)((quint8)rx_buf_.at(0) << 8 | (quint8)rx_buf_.at(1));
        if (rx_buf_.size() < 2 + len) break;
        QByteArray payload = rx_buf_.mid(2, len);
        rx_buf_.remove(0, 2 + len);
        log_line("[tcp]", "recv: " + QString::fromUtf8(payload));
    }
}

void TcpClient::on_disconnected()
{
    log_line("[tcp]", "disconnected, retry " + QString::number(++retry_));
    QTimer::singleShot(1000, this, [this] { socket_.connectToHost(socket_.peerName(), socket_.peerPort()); });
}
