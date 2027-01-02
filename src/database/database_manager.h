#pragma once

#include <QSqlDatabase>
#include <QString>

class DatabaseManager
{
public:
    DatabaseManager();
    ~DatabaseManager();

    bool initialize(QString& errorMessage);

    QSqlDatabase database() const;

private:
    bool createTables(QString& errorMessage);

    QSqlDatabase db;
};