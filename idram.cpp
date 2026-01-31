#include "idram.h"
#include "ninterface.h"
#include <QDir>
#include <QApplication>
#include <QStandardPaths>
#include <QJsonDocument>

QString decodeUnicodeEscapes(const QString &input)
{
    QString out;
    QRegularExpression re(R"(\\u([0-9a-fA-F]{4}))");
    int lastPos = 0;
    auto it = re.globalMatch(input);

    while(it.hasNext()) {
        auto match = it.next();
        out += input.mid(lastPos, match.capturedStart() - lastPos);
        bool ok;
        ushort code = match.captured(1).toUShort(&ok, 16);

        if(ok)
            out += QChar(code);

        lastPos = match.capturedEnd();
    }

    out += input.mid(lastPos);
    return out;
}

IDram::IDram(QObject *parent) : QObject{parent}
{
    mHttp = new NInterface(parent);
    QString path = QStandardPaths::writableLocation(QStandardPaths::AppLocalDataLocation);
    path += "/" +  qApp->applicationName();
    QDir().mkpath(path);
    mFileName = path + "/idram.server.json";
    QFile f(mFileName);

    if(f.open(QIODevice::ReadWrite)) {
        mServer = QJsonDocument::fromJson(f.readAll()).object();

        if(mServer.isEmpty()) {
            requestRegister();
        } else {
            QJsonObject t = mServer["token"].toObject();

            if(t.isEmpty()) {
                requestToken({}, {});
            }
        }
    } else {
    }

    f.close();
}

IDram::~IDram()
{
    mHttp->deleteLater();
}

void IDram::requestRegister()
{
    QString urlStr = "/api/v3/integration/GetServerId";
    mHttp->createHttpQueryLambda("https", "cashback.idram.am", urlStr, QJsonObject{}, [this](const QJsonObject jo) {
        mServer["server"] = jo;
        writeData();
        requestToken({}, {});
    }, [this](const QJsonObject jo) {
        log(QString::fromUtf8(QJsonDocument(jo).toJson(QJsonDocument::Indented)));
    });
}

void IDram::requestToken(std::function<void ()> callback, std::function<void (const QString&)> errCallback)
{
    QJsonObject server = mServer["server"].toObject();
    QJsonObject params;
    params["client_id"] = "csIntegrationClient";
    params["grant_type"] = "CsSoftIdGrant";
    params["scope"] = "csApi offline_access";
    params["localId"] = server["value"].toObject()["localId"].toString();
    QString urlStr = "/connect/token";
    mHttp->createHttpQueryLambdaFormData("https", "csauth.idram.am", urlStr, params, [this,  callback](const QJsonObject jo) {
        qDebug() << jo;
        mServer["token"] = jo;
        writeData();
        callback();
    }, [this, errCallback](const QJsonObject jo) {
        QString err = QString::fromUtf8(QJsonDocument(jo).toJson(QJsonDocument::Indented));
        log(err);
        errCallback(err);
    });
}

void IDram::requestQr(double amount, std::function<void (const QString &idramOrder, const QString &qrContent)> callback, std::function<void (const QString&)> errCallback)
{
    QJsonObject token = mServer["token"].toObject();
    QJsonObject params;
    params["amount"] = amount;
    params["bearer"] = token["access_token"].toString();
    params["product"] = QJsonValue::Null;
    QString urlStr = "/api/V3/Integration/GenerateQR";
    mHttp->createHttpQueryLambda("https", "cashback.idram.am", urlStr, params, [this, callback](const QJsonObject jo) {
        qDebug() << jo;
        mServer["lastQr"] = jo;
        writeData();
        callback(jo["value"].toObject()["orderId"].toString(), jo["value"].toObject()["qrContent"].toString());
    }, [this, errCallback](const QJsonObject jo) {
        QString err = QString::fromUtf8(QJsonDocument(jo).toJson(QJsonDocument::Indented));
        log(err);
        errCallback(err);
    });
}

void IDram::requestCheckPayment(const QString &orderId, std::function<void (const QJsonObject)> callback)
{
    QJsonObject token = mServer["token"].toObject();
    QJsonObject params;
    params["orderId"] = orderId;
    params["bearer"] = token["access_token"].toString();
    mHttp->createHttpQueryLambdaGet("https", "cashback.idram.am", "/api/V3/Integration/CheckPayment",  params, [this, callback](const QJsonObject jo) {
        qDebug() << jo;
        mServer["lastCheck"] = jo;
        writeData();
        callback(jo);
    }, [this](const  QJsonObject  & jo) {
        log(QString::fromUtf8(QJsonDocument(jo).toJson(QJsonDocument::Indented)));
    }, true);
}

void IDram::writeData()
{
    QFile f(mFileName);

    if(f.open(QIODevice::WriteOnly)) {
        f.write(QJsonDocument(mServer).toJson(QJsonDocument::Compact));
    }

    f.close();
}

void IDram::log(const QString &msg)
{
    qDebug() << msg;
    QString path = QStandardPaths::writableLocation(QStandardPaths::TempLocation);
    path += "/" +  qApp->applicationName();
    QDir().mkpath(path);
    mFileName = path + "/idram.log";
    QFile f(mFileName);

    if(f.open(QIODevice::Append)) {
        f.write(QDateTime::currentDateTime().toString("dd.MM.yyyy HH:mm:ss ").toUtf8());
        f.write(decodeUnicodeEscapes(msg).replace("\\", "").toUtf8());
        f.write("\r\n");
    }

    f.close();
}
