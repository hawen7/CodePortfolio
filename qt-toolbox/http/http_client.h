#ifndef HTTP_CLIENT_H
#define HTTP_CLIENT_H
#include <QObject>
#include <QNetworkAccessManager>
#include <QNetworkReply>

class HttpClient : public QObject
{
    Q_OBJECT
public:
    explicit HttpClient(QObject* parent = nullptr);
    void get(const QString& url);

private slots:
    void on_finished(QNetworkReply* reply);

private:
    QNetworkAccessManager nam_;
};
#endif
