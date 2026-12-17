#include "mqtt_packet.h"

namespace mqtt {

/* 剩余长度：每字节低 7 位存数值，最高位表示还有后续字节，最多 4 字节 */
QByteArray encode_remaining_length(quint32 len)
{
    QByteArray out;
    do {
        quint8 b = len % 128;
        len /= 128;
        if (len > 0) b |= 0x80;
        out.append(char(b));
    } while (len > 0 && out.size() < 4);
    return out;
}

int decode_remaining_length(const QByteArray& data, int& pos, quint32& out)
{
    quint32 multiplier = 1, value = 0;
    int n = 0;
    quint8 b;
    do {
        if (pos + n >= data.size() || n >= 4) return -1;
        b = (quint8)data.at(pos + n);
        value += (b & 0x7Fu) * multiplier;
        multiplier *= 128;
        ++n;
    } while (b & 0x80u);
    pos += n;
    out = value;
    return n;
}

QByteArray append_utf8(const QString& s)
{
    QByteArray utf = s.toUtf8();
    QByteArray out;
    out.append(char(utf.size() >> 8));
    out.append(char(utf.size() & 0xFF));
    out.append(utf);
    return out;
}

static QByteArray make_packet(quint8 type, quint8 flags, const QByteArray& body)
{
    QByteArray p;
    p.append(char((type << 4) | (flags & 0x0F)));
    p.append(encode_remaining_length((quint32)body.size()));
    p.append(body);
    return p;
}

QByteArray build_connect(const QString& client_id, quint16 keepalive,
                         const QString& user, const QString& pass)
{
    QByteArray body;
    body.append(append_utf8("MQTT"));
    body.append(char(4));                        /* protocol level 3.1.1 */
    quint8 flags = 0x02;                        /* clean session */
    if (!user.isEmpty()) flags |= 0x80;
    if (!pass.isEmpty()) flags |= 0x40;
    body.append(char(flags));
    body.append(char(keepalive >> 8));
    body.append(char(keepalive & 0xFF));
    body.append(append_utf8(client_id));
    if (!user.isEmpty()) body.append(append_utf8(user));
    if (!pass.isEmpty()) body.append(append_utf8(pass));
    return make_packet(CONNECT, 0, body);
}

QByteArray build_publish(const QString& topic, const QByteArray& payload, quint8 qos)
{
    QByteArray body = append_utf8(topic);
    /* QoS0 无 packet identifier；QoS1/2 需 2 字节，这里由调用方保证 QoS0 使用 */
    if (qos > 0) { body.append(char(0)); body.append(char(1)); }
    body.append(payload);
    return make_packet(PUBLISH, (quint8)(qos << 1), body);
}

QByteArray build_subscribe(const QString& topic, quint16 packet_id, quint8 qos)
{
    QByteArray body;
    body.append(char(packet_id >> 8));
    body.append(char(packet_id & 0xFF));
    body.append(append_utf8(topic));
    body.append(char(qos));
    return make_packet(SUBSCRIBE, 0x02, body);  /* SUBSCRIBE 固定 flags 必须为 0x02 */
}

QByteArray build_pingreq()  { return make_packet(PINGREQ, 0, QByteArray()); }
QByteArray build_disconnect() { return make_packet(DISCONNECT, 0, QByteArray()); }

Parsed parse_packet(const QByteArray& packet)
{
    Parsed r;
    if (packet.size() < 2) return r;
    int pos = 1;
    quint32 remain = 0;
    if (decode_remaining_length(packet, pos, remain) < 0) return r;
    if ((quint32)packet.size() < (quint32)pos + remain) return r;
    r.type = (quint8)((quint8)packet.at(0) >> 4);
    r.payload = packet.mid(pos, (qsizetype)remain);
    if (r.type == PUBLISH && r.payload.size() >= 2) {
        int tlen = (quint8)r.payload.at(0) << 8 | (quint8)r.payload.at(1);
        r.topic = QString::fromUtf8(r.payload.mid(2, tlen));
        r.payload = r.payload.mid(2 + tlen);
    }
    return r;
}

} // namespace mqtt
