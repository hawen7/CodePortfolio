#include "http_client.h"
#include "frame_log.h"

HttpClient::HttpClient(QObject* parent) : QObject(parent)
{
    connect(&nam_, &QNetworkAccessManager::finished, this, &HttpClient::on_finished);
}

void HttpClient::get(const QString& url)
{
    QNetworkRequest req{QUrl(url)};
    req.setRawHeader("User-Agent", "qt-toolbox/1.0");
    req.setTransferTimeout(5000);
    log_line("[http]", "GET " + url);
    nam_.get(req);
}

void HttpClient::on_finished(QNetworkReply* reply)
{
    QVariant redirect = reply->attribute(QNetworkRequest::RedirectionTargetAttribute);
    if (reply->error() != QNetworkReply::NoError) {
        log_line("[http]", "error: " + reply->errorString());
    } else if (redirect.isValid()) {
        log_line("[http]", "redirect -> " + redirect.toString());
    } else {
        QByteArray body = reply->readAll();
        log_line("[http]", "status " +
                 reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toString() +
                 ", body " + QString::number(body.size()) + " bytes");
    }
    reply->deleteLater();
}
