#ifndef TCP_CLIENT_H
#define TCP_CLIENT_H
#include <QObject>
#include <QTcpSocket>
#include <QByteArray>

class TcpClient : public QObject
{
    Q_OBJECT
public:
    explicit TcpClient(QObject* parent = nullptr);
    void connect_to(const QString& host, quint16 port);
    void send_frame(const QByteArray& payload);   /* 2 字节长度前缀 */

private slots:
    void on_connected();
    void on_ready_read();
    void on_disconnected();

private:
    QTcpSocket  socket_;
    QByteArray  rx_buf_;
    quint16     retry_ = 0;
    void parse_frames();
};
#endif
