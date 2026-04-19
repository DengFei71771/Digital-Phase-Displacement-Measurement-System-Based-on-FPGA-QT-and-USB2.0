
#include "mainwindow.h"

#include <QApplication>
#include <QVector> // 1. 引入这个头文件

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    qRegisterMetaType<QVector<quint32>>("QVector<quint32>");

    MainWindow w;
    w.show();
    return a.exec();
}
