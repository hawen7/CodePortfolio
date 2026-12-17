#ifndef FRAME_LOG_H
#define FRAME_LOG_H
#include <QByteArray>
#include <QString>

QString    hex_dump(const QByteArray& data, int bytes_per_line = 16);
void       log_line(const QString& tag, const QString& msg);
quint16    crc16_modbus(const QByteArray& data);

#endif
