#include <QCoreApplication>
#include <QTimer>
#include "mqtt_packet.h"
#include "frame_log.h"
#include <QDebug>

/* 不连 broker 也能跑：打印各报文的字节，验证组包/解包自洽 */
static void self_test()
{
    using namespace mqtt;
    QByteArray c = build_connect("stm32f407-001", 60);
    log_line("[test]", "CONNECT\n" + hex_dump(c));
    QByteArray s = build_subscribe("device/+/status", 1);
    log_line("[test]", "SUBSCRIBE\n" + hex_dump(s));
    QByteArray p = build_publish("device/001/status", "temp=26.5");
    log_line("[test]", "PUBLISH\n" + hex_dump(p));
    auto parsed = parse_packet(p);
    log_line("[test]", "parsed type=" + QString::number(parsed.type)
                       + " topic=" + parsed.topic
                       + " payload=" + QString::fromUtf8(parsed.payload));
    log_line("[test]", "PINGREQ " + hex_dump(build_pingreq()));
    Q_ASSERT(parsed.type == PUBLISH);
    Q_ASSERT(parsed.topic == "device/001/status");
    Q_ASSERT(encode_remaining_length(128) == QByteArray("\x80\x01", 2));
}

int main(int argc, char* argv[])
{
    QCoreApplication app(argc, argv);
    self_test();
    QTimer::singleShot(100, &app, &QCoreApplication::quit);
    return app.exec();
}
