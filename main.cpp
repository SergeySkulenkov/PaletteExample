#include "widget.h"

#include <QApplication>
#include <QStyleFactory>

int main(int argc, char *argv[])
{
    qApp->setStyle(QStyleFactory::create("Fusion"));
    QApplication a(argc, argv);
    Widget w;
    w.show();
    return a.exec();
}
