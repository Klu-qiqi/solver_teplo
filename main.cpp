#include "teplo.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    teplo w;
    w.setWindowTitle("Решение задачи теплопроводности в 2D");
    w.show();
    return a.exec();
}
