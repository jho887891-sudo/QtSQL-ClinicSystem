#ifndef DATABASEMANAGER_H
#define DATABASEMANAGER_H

#include <QSqlDatabase>
#include <QString>

class DatabaseManager
{
public:
    DatabaseManager();
    ~DatabaseManager();

    bool openDatabase(QString *error = nullptr);
    bool verifyLogin(const QString &username, const QString &password,
                     QString *userId, QString *fullName, QString *error = nullptr) const;
    bool addHistory(const QString &userId, const QString &event,
                    QString *error = nullptr) const;

    QSqlDatabase database() const;
    QString databasePath() const;

    static QString passwordHash(const QString &password);

private:
    bool initializeSchema(QString *error);
    bool seedInitialData(QString *error);

    QSqlDatabase m_database;
    QString m_connectionName;
    QString m_databasePath;
};

#endif // DATABASEMANAGER_H
