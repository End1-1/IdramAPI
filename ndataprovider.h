#ifndef NDATAPROVIDER_H
#define NDATAPROVIDER_H

#include <QObject>
#include <QNetworkReply>

class QNetworkAccessManager;
class QElapsedTimer;

class NDataProvider : public QObject
{
    Q_OBJECT
public:
    explicit NDataProvider(QObject *parent = nullptr);

    ~NDataProvider();

    void getData(const QString &connectionProtocol, const QString &host, const QString &route, const QJsonObject &data);

    void getDataFormData(const QString &connectionProtocol, const QString &host, const QString &route, const QJsonObject &data);

    void getDataGet(const QString &connectionProtocol, const QString &host, const QString &route);

    void changeTimeout(int value);

    static bool mDebug;

    static QString sessionKey;

private:
    QElapsedTimer* mTimer;

    QNetworkAccessManager* mNetworkAccessManager;

private slots:
    void queryFinished(QNetworkReply *r);

signals:
    void started();

    void error(const QString&);

    void done(const QJsonObject&);
};

#endif // NDATAPROVIDER_H
