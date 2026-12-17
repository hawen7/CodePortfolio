#include "udp_chat.h"
#include "frame_log.h"

UdpChat::UdpChat(quint16 port, QObject* parent) : QObject(parent)
{
    if (!socket_.bind(QHostAddress::Any, port))
        log_line("[udp]", "bind failed: " + socket_.errorString());
    connect(&socket_, &QUdpSocket::readyRead, this, &UdpChat::on_ready_read);
}

void UdpChat::send(const QString& host, quint16 port, const QByteArray& msg)
{
    qint64 n = socket_.writeDatagram(msg, QHostAddress(host), port);
    log_line("[udp]", "sent " + QString::number(n) + " bytes to " + host);
}

void UdpChat::on_ready_read()
{
    while (socket_.hasPendingDatagrams()) {
        QByteArray d;
        d.resize(qsizetype(socket_.pendingDatagramSize()));
        QHostAddress from;
        quint16 from_port = 0;
        socket_.readDatagram(d.data(), d.size(), &from, &from_port);
        log_line("[udp]", "from " + from.toString() + ":" + QString::number(from_port)
                          + " " + QString::fromUtf8(d));
        log_line("[udp]", hex_dump(d));
    }
}
