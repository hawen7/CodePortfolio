#ifndef SERIAL_TOOL_H
#define SERIAL_TOOL_H
#include <QObject>
#include <QSerialPort>
#include <QByteArray>
#include <QTimer>

/* 串口工具：枚举端口、8N1 配置、帧头+长度+CRC16 解帧、超时重连 */
class SerialTool : public QObject
{
    Q_OBJECT
public:
    explicit SerialTool(QObject* parent = nullptr);
    static QStringList available_ports();
    bool open(const QString& name, int baud = 9600);
    void send_frame(const QByteArray& payload);

private slots:
    void on_ready_read();
    void on_error(QSerialPort::SerialPortError err);
    void try_reopen();

private:
    QSerialPort port_;
    QByteArray  rx_buf_;
    QTimer      retry_timer_;
    QString     port_name_;
    int         baud_ = 9600;
    void parse_frames();
};
#endif
