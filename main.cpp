#include "MainWindow.h"

#include <QApplication>
#include<QFile>
#include"DatabaseManager.h"
int main(int argc, char *argv[])
{
    DatabaseManager::instance();
    QApplication a(argc, argv);
    QFile styFile(":/style/style.qss");
    if(styFile.open(QFile::ReadOnly))
    {
        QString styleSheet = QString(styFile.readAll());
        a.setStyleSheet(styleSheet);
        styFile.close();
    }
    MainWindow w;
    w.show();
    return a.exec();
}
