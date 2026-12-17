#include <QCoreApplication>
#include <QTimer>
#include "udp_chat.h"

int main(int argc, char* argv[])
{
    QCoreApplication app(argc, argv);
    UdpChat a(19999);
    UdpChat b(20000);
    QTimer::singleShot(200, [] {});
    /* 两个本地端点互发，验证数据报边界 */
    QTimer::singleShot(300, [&a] { a.send("127.0.0.1", 20000, "ping from 19999"); });
    QTimer::singleShot(600, [&b] { b.send("127.0.0.1", 19999, "pong from 20000"); });
    QTimer::singleShot(2000, &app, &QCoreApplication::quit);
    return app.exec();
}
