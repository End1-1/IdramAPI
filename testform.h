#ifndef TESTFORM_H
#define TESTFORM_H

#include <QDialog>

namespace Ui
{
class TestForm;
}

class IDram;

class TestForm : public QDialog
{
    Q_OBJECT
public:
    explicit TestForm(QWidget *parent = nullptr);
    ~TestForm();
private slots:
    void on_btnRequest_clicked();

    void on_btnRequest_2_clicked();

private:
    Ui::TestForm* ui;

    IDram* mIdram;
};

#endif // TESTFORM_H
