#include "mainwindow.h"
#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    
    // Set application info for QStandardPaths
    QCoreApplication::setOrganizationName("YourName");
    QCoreApplication::setApplicationName("MovieManager");
    
    MainWindow w;
    w.show();
    
    return a.exec();
}
