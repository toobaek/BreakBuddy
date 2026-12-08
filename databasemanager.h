#ifndef DATABASEMANAGER_H
#define DATABASEMANAGER_H

#include <QSqlDatabase>
#include <QString>

class DatabaseManager
{
private:
    QSqlDatabase database;

public:
    DatabaseManager();

    bool connectDatabase();
    bool isConnected() const;
    QString getLastError() const;

private:
    QString lastError;
};

#endif