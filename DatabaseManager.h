#ifndef DATABASEMANAGER_H
#define DATABASEMANAGER_H

#include <QObject>
#include<QSqlDatabase>
class DatabaseManager : public QObject
{
    Q_OBJECT
public:
    static DatabaseManager& instance();
    bool openDataBase(const QString& path);
    void closeDataBase();
    QString getDbPath() const;
    void setDataBasePath(const QString& path);
    ~DatabaseManager();
private:
    explicit DatabaseManager(QObject *parent = nullptr);
    QSqlDatabase db;
    QString dbPath = "D:/pro/qt6Pro/ManagerSystem/sqllite/skqManSys.db";
signals:
};

#endif // DATABASEMANAGER_H
