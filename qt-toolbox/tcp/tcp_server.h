#ifndef TCP_SERVER_H
#define TCP_SERVER_H
#include <QObject>
#include <QTcpServer>
#include <QHash>
#include <QByteArray>

class TcpServer : public QObject
{
    Q_OBJECT
public:
    explicit TcpServer(QObject* parent = nullptr);
    bool listen(quint16 port);

private slots:
    void on_new_connection();
    void on_client_ready_read();

private:
    QTcpServer                  server_;
    QHash<QTcpSocket*, QByteArray> buffers_;
};
#endif
