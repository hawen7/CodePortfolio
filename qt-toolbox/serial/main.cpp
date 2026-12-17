#include <QCoreApplication>
#include <QTimer>
#include "serial_tool.h"
#include "frame_log.h"

int main(int argc, char* argv[])
{
    QCoreApplication app(argc, argv);
    log_line("[serial]", "available ports:");
    for (const QString& p : SerialTool::available_ports()) log_line("[serial]", "  " + p);
    /* 无硬件时不打开端口，仅演示端口枚举；接上设备后传端口名即可收发 */
    if (argc >= 2) {
        SerialTool t;
        t.open(argv[1], 9600);
        QTimer::singleShot(500, [&t] { t.send_frame("read_reg 0x0001"); });
    }
    QTimer::singleShot(2000, &app, &QCoreApplication::quit);
    return app.exec();
}
