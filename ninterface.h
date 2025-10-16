#ifndef NINTERFACE_H
#define NINTERFACE_H

#include <QObject>
#include <QJsonObject>

class NLoadingDlg;

class NInterface : public QObject
{
    Q_OBJECT
public:
    explicit NInterface(QObject *parent = nullptr);

    ~NInterface();

    char* fErrorSlot;

    QObject* fErrorObject;

    void createHttpQueryLambda(const QString &connectionProtocol, const QString &host, const QString &route, const QJsonObject &params,
                               std::function<void(const QJsonObject&)> callback,
                               std::function<void (const QJsonObject&)> errCallback,
                               const QVariant &marks = QVariant(), bool progress = true, int timeout = 60000);

    void createHttpQueryLambdaFormData(const QString &connectionProtocol, const QString &host, const QString &route, const QJsonObject &params,
                                       std::function<void(const QJsonObject&)> callback,
                                       std::function<void (const QJsonObject&)> errCallback,
                                       const QVariant &marks = QVariant(), bool progress = true, int timeout = 60000);

    void createHttpQueryLambdaGet(
        const QString &connectionProtocol,
        const QString &host,
        const QString &route,
        const QJsonObject &params,
        std::function<void (const QJsonObject&)> callback,
        std::function<void (const QJsonObject&)> errCallback,
        bool progress, int timeout = 60000);

public slots:
    void httpQueryStarted();

    void httpQueryFinished(QObject *sender);

    void httpQueryError(const QString &err);

private:
    NLoadingDlg* fLoadingDlg;

    bool fProgress;

signals:
    void errorMsg(QString);
};

#endif // NINTERFACE_H
