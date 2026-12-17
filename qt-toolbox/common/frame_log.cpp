#include "frame_log.h"
#include <QDateTime>
#include <QTextStream>
#include <QDebug>

QString hex_dump(const QByteArray& data, int bytes_per_line)
{
    QString out;
    QTextStream ts(&out);
    for (int i = 0; i < data.size(); ++i) {
        ts << QString("%1 ").arg((quint8)data.at(i), 2, 16, QChar('0')).toUpper();
        if ((i + 1) % bytes_per_line == 0) ts << "\n";
    }
    return out;
}

void log_line(const QString& tag, const QString& msg)
{
    QString t = QDateTime::currentDateTime().toString("HH:mm:ss.zzz");
    QTextStream(stdout) << "[" << t << "] " << tag << " " << msg << "\n";
}

/* Modbus CRC16，poly 0xA001，init 0xFFFF，可用于串口帧校验 */
quint16 crc16_modbus(const QByteArray& data)
{
    quint16 crc = 0xFFFF;
    for (char c : data) {
        crc ^= (quint8)c;
        for (int i = 0; i < 8; ++i)
            crc = (crc & 1u) ? (quint16)((crc >> 1) ^ 0xA001u) : (quint16)(crc >> 1);
    }
    return crc;
}
