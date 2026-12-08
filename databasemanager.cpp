#include "databasemanager.h"

#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>
#include <QFileInfo>

DatabaseManager::DatabaseManager()
{
}

bool DatabaseManager::connectDatabase()
{
    QString databasePath =
        "/Users/tooba/Desktop/breakbuddy.db";

    // Check whether the database exists
    if (!QFileInfo::exists(databasePath))
    {
        lastError = "Database file not found.";
        qDebug() << lastError;

        return false;
    }

    // Check whether SQLite driver is available
    if (!QSqlDatabase::isDriverAvailable("QSQLITE"))
    {
        lastError = "SQLite driver is not available.";
        qDebug() << lastError;

        return false;
    }

    // Create or reuse database connection
    if (QSqlDatabase::contains("BreakBuddyConnection"))
    {
        database = QSqlDatabase::database(
            "BreakBuddyConnection", false);
    }
    else
    {
        database = QSqlDatabase::addDatabase(
            "QSQLITE", "BreakBuddyConnection");
    }

    database.setDatabaseName(databasePath);

    // Open database
    if (!database.open())
    {
        lastError = database.lastError().text();

        qDebug() << "Database connection failed:"
                 << lastError;

        return false;
    }

    // Enable foreign key constraints
    QSqlQuery query(database);

    if (!query.exec("PRAGMA foreign_keys = ON"))
    {
        lastError = query.lastError().text();

        database.close();

        return false;
    }

    lastError.clear();

    qDebug() << "Break Buddy database connected successfully!";

    qDebug() << "Available tables:"
             << database.tables();

    return true;
}

bool DatabaseManager::isConnected() const
{
    return database.isOpen();
}

QString DatabaseManager::getLastError() const
{
    return lastError;
}