#include "DatabaseManager.h"


#include<QDebug>
DatabaseManager &DatabaseManager::instance()
{
    static DatabaseManager instance;
    return instance;
}

bool DatabaseManager::openDataBase(const QString &path)
{
    db.setDatabaseName(path);
    if(!db.open())
    {
        qDebug()<<"无法打开数据库";
        return false;
    }

    return true;
}

void DatabaseManager::closeDataBase()
{
    if(db.isOpen())
    {
        db.close();
    }
}

QString DatabaseManager::getDbPath() const
{
    return dbPath;
}

void DatabaseManager::setDataBasePath(const QString &path)
{
    if(dbPath != path)
    {
        dbPath = path;
        closeDataBase();
        openDataBase(path);
    }
}

DatabaseManager::~DatabaseManager()
{
    closeDataBase();
}

DatabaseManager::DatabaseManager(QObject *parent)
    : QObject{parent}
{
    db = QSqlDatabase::addDatabase("QSQLITE");
    openDataBase(dbPath);
}
