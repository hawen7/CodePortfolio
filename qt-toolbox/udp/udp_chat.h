#ifndef UDP_CHAT_H
#define UDP_CHAT_H
#include <QObject>
#include <QUdpSocket>

class UdpChat : public QObject
{
    Q_OBJECT
public:
    explicit UdpChat(quint16 port, QObject* parent = nullptr);
    void send(const QString& host, quint16 port, const QByteArray& msg);

private slots:
    void on_ready_read();

private:
    QUdpSocket socket_;
};
#endif
