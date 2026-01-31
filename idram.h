#ifndef IDRAM_H
#define IDRAM_H

#include <QObject>
#include <QJsonObject>

class NInterface;

class IDram : public QObject
{
    Q_OBJECT
public:
    explicit IDram(QObject *parent = nullptr);

    ~IDram();

    void requestRegister();

    void requestToken(std::function<void ()> callback, std::function<void (const QString&)> errCallback);

    void requestQr(double amount, std::function<void (const QString &idramOrder, const QString &qrContent)> callback, std::function<void (const QString&)> errCallback);

    void requestCheckPayment(const QString &orderId, std::function<void (const QJsonObject jo)> callback);

    QJsonObject mServer;

private:
    NInterface* mHttp;

    QString mFileName;

    void writeData();

    void log(const QString &msg);
};

#endif // IDRAM_H
