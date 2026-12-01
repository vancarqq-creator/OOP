#include "mainwindow.h"
#include "numbersmodel.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    NumbersModel model;
    MainWindow w(model);
    w.show();
    return QApplication::exec();
}
