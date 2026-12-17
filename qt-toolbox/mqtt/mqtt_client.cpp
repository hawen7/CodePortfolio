#include "mqtt_client.h"
#include "mqtt_packet.h"
#include "frame_log.h"

MqttClient::MqttClient(QObject* parent) : QObject(parent)
{
    connect(&socket_, &QTcpSocket::connected, this, &MqttClient::on_connected);
    connect(&socket_, &QTcpSocket::readyRead, this, &MqttClient::on_ready_read);
    connect(&ping_timer_, &QTimer::timeout, this, &MqttClient::send_ping);
}

void MqttClient::connect_to_broker(const QString& host, quint16 port, const QString& id)
{
    client_id_ = id;
    socket_.connectToHost(host, port);
}

void MqttClient::on_connected()
{
    QByteArray conn = mqtt::build_connect(client_id_, 60);
    socket_.write(conn);
    log_line("[mqtt]", "CONNECT\n" + hex_dump(conn));
    ping_timer_.start(30000);
}

/* TCP 是字节流，必须先按"固定头 + 剩余长度"切成完整报文再解析 */
void MqttClient::on_ready_read()
{
    rx_buf_.append(socket_.readAll());
    while (!rx_buf_.isEmpty()) {
        int pos = 1;
        quint32 remain = 0;
        int n = mqtt::decode_remaining_length(rx_buf_, pos, remain);
        if (n < 0 && rx_buf_.size() < 5) break;      /* 长度字段还没收全 */
        if (n < 0) { rx_buf_.clear(); break; }        /* 非法长度，丢弃重同步 */
        int total = pos + (int)remain;
        if (rx_buf_.size() < total) break;
        QByteArray packet = rx_buf_.left(total);
        rx_buf_.remove(0, total);
        handle_packet(packet);
    }
}

void MqttClient::handle_packet(const QByteArray& packet)
{
    auto p = mqtt::parse_packet(packet);
    log_line("[mqtt]", "recv type=" + QString::number(p.type) + "\n" + hex_dump(packet));
    if (p.type == mqtt::CONNACK) {
        bool ok = p.payload.size() >= 2 && (quint8)p.payload.at(1) == 0;
        log_line("[mqtt]", ok ? "CONNACK accepted" : "CONNACK rejected");
        if (ok) {
            socket_.write(mqtt::build_subscribe("device/+/status", 1, 0));
            socket_.write(mqtt::build_publish("device/001/status",
                                              QByteArray("temp=26.5,hum=48"), 0));
        }
    } else if (p.type == mqtt::PUBLISH) {
        log_line("[mqtt]", "topic=" + p.topic + " payload=" + QString::fromUtf8(p.payload));
    }
}

void MqttClient::send_ping()
{
    if (socket_.state() == QAbstractSocket::ConnectedState)
        socket_.write(mqtt::build_pingreq());
}
