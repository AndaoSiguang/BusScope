#include "mainwindow.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    QCoreApplication::setOrganizationName(QStringLiteral("Poker"));
    QCoreApplication::setApplicationName(QStringLiteral("BusScope"));

    MainWindow window;
    window.show();

    return QApplication::exec();
}
