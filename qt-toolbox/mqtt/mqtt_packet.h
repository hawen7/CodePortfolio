#ifndef MQTT_PACKET_H
#define MQTT_PACKET_H
#include <QByteArray>
#include <QString>
#include <QVector>

/* MQTT 3.1.1 报文手工组包 / 解包，不依赖任何 MQTT 库 */
namespace mqtt {

enum PacketType : quint8 {
    CONNECT     = 1,
    CONNACK     = 2,
    PUBLISH     = 3,
    PUBACK      = 4,
    SUBSCRIBE   = 8,
    SUBACK      = 9,
    UNSUBSCRIBE = 10,
    PINGREQ     = 12,
    PINGRESP    = 13,
    DISCONNECT  = 14
};

QByteArray encode_remaining_length(quint32 len);
int        decode_remaining_length(const QByteArray& data, int& pos, quint32& out);
QByteArray append_utf8(const QString& s);

QByteArray build_connect(const QString& client_id, quint16 keepalive = 60,
                         const QString& user = QString(), const QString& pass = QString());
QByteArray build_publish(const QString& topic, const QByteArray& payload, quint8 qos = 0);
QByteArray build_subscribe(const QString& topic, quint16 packet_id, quint8 qos = 0);
QByteArray build_pingreq();
QByteArray build_disconnect();

/* 返回解析出的 (type, payload)；不足一帧返回 type=0 */
struct Parsed { quint8 type = 0; QByteArray payload; QString topic; };
Parsed parse_packet(const QByteArray& packet);

} // namespace mqtt
#endif
