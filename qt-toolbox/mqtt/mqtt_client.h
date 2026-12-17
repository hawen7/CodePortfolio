#ifndef MQTT_CLIENT_H
#define MQTT_CLIENT_H
#include <QObject>
#include <QTcpSocket>
#include <QByteArray>
#include <QTimer>

/* 用 QTcpSocket 承载手工组包的 MQTT 报文 */
class MqttClient : public QObject
{
    Q_OBJECT
public:
    explicit MqttClient(QObject* parent = nullptr);
    void connect_to_broker(const QString& host, quint16 port, const QString& id);

private slots:
    void on_connected();
    void on_ready_read();
    void send_ping();

private:
    QTcpSocket socket_;
    QByteArray rx_buf_;
    QTimer     ping_timer_;
    QString    client_id_;
    void handle_packet(const QByteArray& packet);
};
#endif
