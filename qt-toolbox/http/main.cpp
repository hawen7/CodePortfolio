#include <QCoreApplication>
#include <QTimer>
#include "http_client.h"

int main(int argc, char* argv[])
{
    QCoreApplication app(argc, argv);
    HttpClient c;
    QTimer::singleShot(100, [&c] { c.get("http://127.0.0.1:18080/status"); });
    QTimer::singleShot(3000, &app, &QCoreApplication::quit);
    return app.exec();
}
