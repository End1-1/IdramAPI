#include <QApplication>
#include "testform.h"

int main(int argc, char* argv[])
{
    QApplication a(argc, argv);
    auto tf = new TestForm();
    tf->show();
    a.exec();
}
