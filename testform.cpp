#include "testform.h"
#include "ui_testform.h"
#include "idram.h"

TestForm::TestForm(QWidget *parent) : QDialog(parent), ui(new Ui::TestForm)
{
    ui->setupUi(this);
    mIdram = new IDram(this);
}

TestForm::~TestForm() { delete ui; }

void TestForm::on_btnRequest_clicked()
{
    mIdram->requestToken([this] {
        mIdram->requestQr(ui->leAmount->text().toDouble(), [this](const QString & idramOrder, const QString & qrContent)  {
            ui->teResponse->append(idramOrder);
            ui->teResponse->append(qrContent);
        });
    });
}

void TestForm::on_btnRequest_2_clicked()
{
    mIdram->requestToken([this] {
        mIdram->requestCheckPayment("aaaa", [](const QJsonObject & jo) {
            qDebug() << jo;
        });
    });
}
