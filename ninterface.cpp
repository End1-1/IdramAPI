#include "ninterface.h"
#include "nloadingdlg.h"
#include "ndataprovider.h"

NInterface::NInterface(QObject *parent)
    : QObject{parent},
      fErrorSlot(nullptr),
      fErrorObject(nullptr),
      fLoadingDlg(nullptr)
{
}

NInterface::~NInterface()
{
    if(fLoadingDlg) {
        fLoadingDlg->deleteLater();
    }
}

void NInterface::createHttpQueryLambda(const QString &connectionProtocol, const QString &host, const QString &route, const QJsonObject &params,
                                       std::function<void (const QJsonObject&)> callback,
                                       std::function<void (const QJsonObject&)> errCallback,
                                       const QVariant &marks, bool progress, int timeout)
{
    fProgress = progress;
    auto *np = new NDataProvider();
    np->changeTimeout(timeout);
    connect(np, &NDataProvider::started, this, &NInterface::httpQueryStarted);
    connect(np, &NDataProvider::error, this->parent(), [this, np, errCallback](const QString & msg) {
        if(fProgress && fLoadingDlg) {
            fLoadingDlg->hide();
        }

        if(fProgress) {
            emit errorMsg(msg);
        }

        errCallback({{"status", 1}, {"errorMessage", msg}});
        np->deleteLater();
    });
    connect(np, &NDataProvider::done, this->parent(), [this, np, callback](const QJsonObject & data) {
        callback(data);

        if(fProgress && fLoadingDlg) {
            fLoadingDlg->hide();
        }

        np->deleteLater();
    });
    np->setProperty("marks", marks);
    np->getData(connectionProtocol, host, route, params);
}

void NInterface::createHttpQueryLambdaFormData(const QString &connectionProtocol, const QString &host, const QString &route, const QJsonObject &params, std::function<void (const QJsonObject&)> callback, std::function<void (const QJsonObject&)> errCallback, const QVariant &marks, bool progress, int timeout)
{
    fProgress = progress;
    auto *np = new NDataProvider();
    np->changeTimeout(timeout);
    connect(np, &NDataProvider::started, this, &NInterface::httpQueryStarted);
    connect(np, &NDataProvider::error, this->parent(), [this, np, errCallback](const QString & msg) {
        if(fProgress && fLoadingDlg) {
            fLoadingDlg->hide();
        }

        if(fProgress) {
            emit errorMsg(msg);
        }

        errCallback({{"status", 1}, {"errorMessage", msg}});
        np->deleteLater();
    });
    connect(np, &NDataProvider::done, this->parent(), [this, np, callback](const QJsonObject & data) {
        callback(data);

        if(fProgress && fLoadingDlg) {
            fLoadingDlg->hide();
        }

        np->deleteLater();
    });
    np->getDataFormData(connectionProtocol, host, route, params);
}

void NInterface::createHttpQueryLambdaGet(const QString &connectionProtocol, const QString &host, const QString &route, const QJsonObject &params,
        std::function<void (const QJsonObject&)> callback,
        std::function<void (const QJsonObject&)> errCallback,
        bool progress, int timeout)
{
    fProgress = progress;
    auto *np = new NDataProvider();
    np->changeTimeout(timeout);
    connect(np, &NDataProvider::started, this, &NInterface::httpQueryStarted);
    connect(np, &NDataProvider::error, this->parent(), [this, np, errCallback](const QString & msg) {
        if(fProgress && fLoadingDlg) {
            fLoadingDlg->hide();
        }

        if(fProgress) {
            emit errorMsg(msg);
        }

        errCallback({{"status", 1}, {"errorMessage", msg}});
        np->deleteLater();
    });
    connect(np, &NDataProvider::done, this->parent(), [this, np, callback](const QJsonObject & data) {
        callback(data);

        if(fProgress && fLoadingDlg) {
            fLoadingDlg->hide();
        }

        np->deleteLater();
    });
    QStringList queryParts;

    for(auto it = params.constBegin(); it != params.constEnd(); ++it) {
        if(it.key() == "bearer") {
            np->sessionKey = it.value().toString();
            continue;
        }

        queryParts << QUrl::toPercentEncoding(it.key()) + "=" + QUrl::toPercentEncoding(it.value().toString());
    }

    QString queryString = queryParts.join("&");
    QString fullRoute = route;

    if(!queryString.isEmpty()) {
        fullRoute += "?" + queryString;
    }

    if(params.contains("bearer")) {
        np->sessionKey = params["bearer"].toString();
    }

    np->getDataGet(connectionProtocol, host, fullRoute);
}

void NInterface::httpQueryStarted()
{
    if(!fLoadingDlg) {
        if(fProgress) {
            fLoadingDlg = new NLoadingDlg(static_cast<QWidget*>(this->parent()));
        }
    }

    if(fProgress) {
        fLoadingDlg->resetSeconds();
        fLoadingDlg->open();
    }
}

void NInterface::httpQueryFinished(QObject *sender)
{
    if(fLoadingDlg) {
        fLoadingDlg->hide();
    }

    sender->deleteLater();
}

void NInterface::httpQueryError(const QString &err)
{
    httpQueryFinished(sender());
    QString e = err;

    if(err.contains("Unauthorized")) {
        e = tr("Unauthorized");
    }

    if(fProgress) {
        emit errorMsg(e);
    }
}
