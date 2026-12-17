#include <QCoreApplication>
#include <QTimer>
#include "tcp_server.h"
#include "tcp_client.h"
#include "frame_log.h"

/* 单机自测：起服务端再连自己，验证长度前缀拆帧与断线重连 */
int main(int argc, char* argv[])
{
    QCoreApplication app(argc, argv);
    TcpServer srv;
    if (!srv.listen(18888)) return 1;
    TcpClient cli;
    QTimer::singleShot(100, [&cli] { cli.connect_to("127.0.0.1", 18888); });
    QTimer::singleShot(2500, &app, &QCoreApplication::quit);
    return app.exec();
}
