#include "serial_tool.h"
#include "frame_log.h"
#include <QSerialPortInfo>

SerialTool::SerialTool(QObject* parent) : QObject(parent)
{
    connect(&port_, &QSerialPort::readyRead, this, &SerialTool::on_ready_read);
    connect(&port_, &QSerialPort::errorOccurred, this, &SerialTool::on_error);
    connect(&retry_timer_, &QTimer::timeout, this, &SerialTool::try_reopen);
}

QStringList SerialTool::available_ports()
{
    QStringList out;
    for (const QSerialPortInfo& info : QSerialPortInfo::availablePorts())
        out << (info.portName() + " | " + info.description() + " | " + info.manufacturer());
    return out;
}

bool SerialTool::open(const QString& name, int baud)
{
    port_name_ = name;
    baud_ = baud;
    port_.setPortName(name);
    port_.setBaudRate(baud);
    port_.setDataBits(QSerialPort::Data8);
    port_.setParity(QSerialPort::NoParity);
    port_.setStopBits(QSerialPort::OneStop);
    port_.setFlowControl(QSerialPort::NoFlowControl);
    if (!port_.open(QIODevice::ReadWrite)) {
        log_line("[serial]", "open failed: " + port_.errorString());
        retry_timer_.start(2000);
        return false;
    }
    retry_timer_.stop();
    log_line("[serial]", "opened " + name + " @ " + QString::number(baud));
    return true;
}

void SerialTool::send_frame(const QByteArray& payload)
{
    QByteArray frame;
    frame.append(char(0xAA));
    frame.append(char(0x55));
    frame.append(char(payload.size()));
    frame.append(payload);
    quint16 c = crc16_modbus(frame);
    frame.append(char(c & 0xFF));
    frame.append(char(c >> 8));
    port_.write(frame);
    log_line("[serial]", "sent\n" + hex_dump(frame));
}

void SerialTool::on_ready_read()
{
    rx_buf_.append(port_.readAll());
    parse_frames();
}

/* 状态机式解帧：找帧头、校验长度、校验 CRC，异常数据丢弃并重同步 */
void SerialTool::parse_frames()
{
    while (rx_buf_.size() >= 5) {
        int head = rx_buf_.indexOf(QByteArray("\xAA\x55", 2));
        if (head < 0) { rx_buf_.clear(); return; }
        if (head > 0) rx_buf_.remove(0, head);
        if (rx_buf_.size() < 3) return;
        int len = (quint8)rx_buf_.at(2);
        int total = 3 + len + 2;
        if (rx_buf_.size() < total) return;
        QByteArray frame = rx_buf_.left(total);
        rx_buf_.remove(0, total);
        quint16 got = (quint16)((quint8)frame.at(total - 1) << 8 | (quint8)frame.at(total - 2));
        if (crc16_modbus(frame.left(total - 2)) != got) {
            log_line("[serial]", "CRC error, drop frame");
            continue;
        }
        log_line("[serial]", "frame: " + QString::fromUtf8(frame.mid(3, len)));
    }
}

void SerialTool::on_error(QSerialPort::SerialPortError err)
{
    if (err == QSerialPort::NoError) return;
    log_line("[serial]", "error " + QString::number(err) + ": " + port_.errorString());
    if (err == QSerialPort::ResourceError) {
        port_.close();
        retry_timer_.start(2000);
    }
}

void SerialTool::try_reopen()
{
    if (port_.isOpen()) return;
    log_line("[serial]", "reconnecting " + port_name_);
    open(port_name_, baud_);
}
