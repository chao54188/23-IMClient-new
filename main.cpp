#include "kernel.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    // LoginWidget w;
    // w.show();


    //定义核心管理类的对象
    Kernel kernel;


    return a.exec();
}
