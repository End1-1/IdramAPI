#include "ndataprovider.h"
#include <QHostInfo>
#include <QNetworkAccessManager>
#include <QNetworkRequest>
#include <QNetworkReply>
#include <QSslConfiguration>
#include <QJsonDocument>
#include <QJsonObject>
#include <QElapsedTimer>
#include <QHttpPart>
#include <QUrlQuery>

bool  NDataProvider::mDebug = false;
QString NDataProvider::sessionKey;

NDataProvider::NDataProvider(QObject *parent)
    : QObject(parent)
{
    mNetworkAccessManager = new QNetworkAccessManager(this);
    mNetworkAccessManager->setTransferTimeout(60000);
    connect(mNetworkAccessManager, &QNetworkAccessManager::finished, this, &NDataProvider::queryFinished);
    mTimer = new QElapsedTimer();
}

NDataProvider::~NDataProvider()
{
    delete mTimer;
}

void NDataProvider::getData(const QString &connectionProtocol, const QString &host, const QString &route, const QJsonObject &data)
{
    int connectionPort = connectionProtocol == "https" ? 443 : 80;;
    mTimer->restart();
    emit started();
    QString url = QString("%1://%2:%3/%4").arg(connectionProtocol, host, QString::number(connectionPort),
                  route);
    QNetworkRequest rq(url);
    rq.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");

    if(data.contains("bearer")) {
        sessionKey = data["bearer"].toString();
    }

    rq.setRawHeader("Authorization", "Bearer " + sessionKey.toUtf8());
    QJsonObject jo;
#ifdef QT_DEBUG
    jo["debug"] = true;
#endif
    QStringList keys = data.keys();

    for(const auto &s : std::as_const(keys)) {
        if(s == "bearer") {
            continue;
        }

        jo[s] = data[s];
    }

#ifdef QT_DEBUG
    qDebug() << url <<  QJsonDocument(jo).toJson(QJsonDocument::Compact);
#endif
    mNetworkAccessManager->post(rq, QJsonDocument(jo).toJson(QJsonDocument::Compact));
}

void NDataProvider::getDataFormData(const QString &connectionProtocol, const QString &host, const QString &route, const QJsonObject &data)
{
    int connectionPort = connectionProtocol == "https" ? 443 : 80;
    mTimer->restart();
    emit started();
    QString url = QString("%1://%2:%3/%4")
                  .arg(connectionProtocol, host, QString::number(connectionPort), route);
    QNetworkRequest rq(url);
    rq.setHeader(QNetworkRequest::ContentTypeHeader,
                 QVariant(QStringLiteral("application/x-www-form-urlencoded; charset=UTF-8")));
    QUrlQuery query;
    QStringList keys = data.keys();

    for(const auto &key : std::as_const(keys)) {
        query.addQueryItem(key, data.value(key).toString());
    }

#ifdef QT_DEBUG
    qDebug() << url << query.toString(QUrl::FullyEncoded);
#endif
    mNetworkAccessManager->post(rq, query.toString(QUrl::FullyEncoded).toUtf8());
}

void NDataProvider::getDataGet(const QString &connectionProtocol, const QString &host, const QString &route)
{
    int connectionPort = connectionProtocol == "https" ? 443 : 80;
    mTimer->restart();
    emit started();
    QString url = QString("%1://%2:%3/%4")
                  .arg(connectionProtocol, host, QString::number(connectionPort), route);
    QNetworkRequest rq(url);

    if(!sessionKey.isEmpty()) {
        rq.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
        rq.setRawHeader("Authorization", "Bearer " + sessionKey.toUtf8());
    }

    QUrlQuery query;
#ifdef QT_DEBUG
    qDebug() << url << query.toString(QUrl::FullyEncoded);
#endif
    mNetworkAccessManager->get(rq, query.toString(QUrl::FullyEncoded).toUtf8());
}

void NDataProvider::changeTimeout(int value)
{
    mNetworkAccessManager->setTransferTimeout(value);
}

void NDataProvider::queryFinished(QNetworkReply *r)
{
    if(r->error() != QNetworkReply::NoError) {
        QString err = r->errorString() + r->readAll();

        if(err.contains("access denied", Qt::CaseInsensitive)) {
            err = tr("Access denied");
        } else if(err.contains("Application version must be", Qt::CaseInsensitive)) {
            emit error(err);
            QJsonObject  je = QJsonDocument::fromJson(err.toUtf8()).object();
            err = QString("<p>%1</p><p><a href=\"launch-updater?version=%3\">%2</a></p>")
                  .arg(tr("You must upgrade the application to continue using it"),
                       tr("Click here to launch updater"),
                       je["expected_version"].toString());
        } else if(err.contains("server replied:")) {
            int index = err.indexOf("server replied:") + 15;
            err = err.mid(index, err.length());
        } else if(err.contains("<html>")) {
            err = err.mid(err.indexOf("<html>"), err.length());
        } else  if(err.contains("Unauthorized", Qt::CaseInsensitive)) {
            err = tr("Access denied");
        } else {
            int index = err.indexOf("Server error");

            if(index > -1) {
                index += 12;
            } else {
                index = 0;
            }

            err = err.mid(index, err.length());
        }

        emit error(err);
        r->deleteLater();
        return;
    }

    QByteArray ba = r->readAll();
    r->deleteLater();
    QJsonParseError err;
    QJsonObject jdoc = QJsonDocument::fromJson(ba, &err).object();

    if(err.error == QJsonParseError::NoError) {
        emit done(jdoc);
    } else {
        emit error(ba);
    }
}
