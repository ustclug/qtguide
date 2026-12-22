#include "imageviewmainwindow.h"
#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    ImageViewMainWindow w;
    w.show();

    return a.exec();
}
