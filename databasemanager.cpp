#include "databasemanager.h"

#include <QCryptographicHash>
#include <QDateTime>
#include <QDir>
#include <QFileInfo>
#include <QSqlError>
#include <QSqlQuery>
#include <QStandardPaths>
#include <QStringList>
#include <QUuid>

DatabaseManager::DatabaseManager()
    : m_connectionName(QStringLiteral("clinic_connection"))
{
}

DatabaseManager::~DatabaseManager()
{
    if (m_database.isValid()) {
        m_database.close();
        m_database = QSqlDatabase();
        QSqlDatabase::removeDatabase(m_connectionName);
    }
}

QString DatabaseManager::passwordHash(const QString &password)
{
    return QString::fromLatin1(
        QCryptographicHash::hash(password.toUtf8(), QCryptographicHash::Sha256).toHex());
}

bool DatabaseManager::openDatabase(QString *error)
{
    const QString configuredPath = qEnvironmentVariable("CLINIC_DB_PATH");
    if (!configuredPath.isEmpty()) {
        m_databasePath = configuredPath;
    } else {
        const QString appData = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
        if (!QDir().mkpath(appData)) {
            if (error) *error = QStringLiteral("无法创建应用数据目录：%1").arg(appData);
            return false;
        }
        m_databasePath = appData + QStringLiteral("/clinic.db");
    }

    const QFileInfo dbInfo(m_databasePath);
    if (!QDir().mkpath(dbInfo.absolutePath())) {
        if (error) *error = QStringLiteral("无法创建数据库目录：%1").arg(dbInfo.absolutePath());
        return false;
    }

    if (QSqlDatabase::contains(m_connectionName)) {
        m_database = QSqlDatabase::database(m_connectionName);
    } else {
        m_database = QSqlDatabase::addDatabase(QStringLiteral("QSQLITE"), m_connectionName);
    }

    if (!m_database.isValid()) {
        if (error) *error = QStringLiteral("QSQLITE 驱动不可用，请检查 Qt 的 sqldrivers 插件部署。");
        return false;
    }

    m_database.setDatabaseName(m_databasePath);
    if (!m_database.open()) {
        if (error) *error = QStringLiteral("打开数据库失败：%1\n数据库路径：%2")
                                .arg(m_database.lastError().text(), m_databasePath);
        return false;
    }

    QSqlQuery pragma(m_database);
    if (!pragma.exec(QStringLiteral("PRAGMA foreign_keys = ON"))) {
        if (error) *error = QStringLiteral("启用外键约束失败：%1").arg(pragma.lastError().text());
        return false;
    }

    if (!initializeSchema(error) || !seedInitialData(error))
        return false;

    return true;
}

bool DatabaseManager::initializeSchema(QString *error)
{
    const QStringList statements = {
        QStringLiteral("CREATE TABLE IF NOT EXISTS User ("
                       "ID TEXT PRIMARY KEY, FULLNAME TEXT NOT NULL, "
                       "USERNAME TEXT NOT NULL UNIQUE, PASSWORD TEXT NOT NULL)"),
        QStringLiteral("CREATE TABLE IF NOT EXISTS Patient ("
                       "ID TEXT PRIMARY KEY, ID_CARD TEXT NOT NULL UNIQUE, "
                       "NAME TEXT NOT NULL, SEX INTEGER NOT NULL CHECK(SEX IN (0,1)), "
                       "DOB TEXT NOT NULL, HEIGHT REAL NOT NULL DEFAULT 0, "
                       "WEIGHT REAL NOT NULL DEFAULT 0, MOBILEPHONE TEXT, "
                       "AGE INTEGER NOT NULL CHECK(AGE >= 0), CREATEDTIMESTAMP TEXT NOT NULL)"),
        QStringLiteral("CREATE TABLE IF NOT EXISTS History ("
                       "ID TEXT PRIMARY KEY, USER_ID TEXT NOT NULL, EVENT TEXT NOT NULL, "
                       "TIMESTAMP TEXT NOT NULL, "
                       "FOREIGN KEY(USER_ID) REFERENCES User(ID))"),
        QStringLiteral("CREATE TABLE IF NOT EXISTS Department ("
                       "ID TEXT PRIMARY KEY, NAME TEXT NOT NULL UNIQUE)"),
        QStringLiteral("CREATE TABLE IF NOT EXISTS Doctor ("
                       "ID TEXT PRIMARY KEY, EMPLOYEE_NO TEXT NOT NULL UNIQUE, "
                       "NAME TEXT NOT NULL, DEPARTMENT_ID TEXT, "
                       "FOREIGN KEY(DEPARTMENT_ID) REFERENCES Department(ID))")
    };

    QSqlQuery query(m_database);
    for (const QString &sql : statements) {
        if (!query.exec(sql)) {
            if (error) *error = QStringLiteral("创建数据表失败：%1\nSQL：%2")
                                    .arg(query.lastError().text(), sql);
            return false;
        }
    }
    return true;
}

bool DatabaseManager::seedInitialData(QString *error)
{
    QSqlQuery countQuery(m_database);
    if (!countQuery.exec(QStringLiteral("SELECT COUNT(*) FROM User")) || !countQuery.next()) {
        if (error) *error = QStringLiteral("检查初始用户失败：%1").arg(countQuery.lastError().text());
        return false;
    }

    if (countQuery.value(0).toInt() == 0) {
        QSqlQuery insertUser(m_database);
        insertUser.prepare(QStringLiteral(
            "INSERT INTO User(ID, FULLNAME, USERNAME, PASSWORD) VALUES(?, ?, ?, ?)"));
        insertUser.addBindValue(QStringLiteral("U0001"));
        insertUser.addBindValue(QStringLiteral("系统管理员"));
        insertUser.addBindValue(QStringLiteral("admin"));
        insertUser.addBindValue(passwordHash(QStringLiteral("123456")));
        if (!insertUser.exec()) {
            if (error) *error = QStringLiteral("创建默认用户失败：%1").arg(insertUser.lastError().text());
            return false;
        }
    }

    QSqlQuery departmentCount(m_database);
    if (!departmentCount.exec(QStringLiteral("SELECT COUNT(*) FROM Department")) || !departmentCount.next()) {
        if (error) *error = QStringLiteral("检查科室数据失败：%1").arg(departmentCount.lastError().text());
        return false;
    }
    if (departmentCount.value(0).toInt() == 0) {
        QSqlQuery insertDepartment(m_database);
        insertDepartment.prepare(QStringLiteral("INSERT INTO Department(ID, NAME) VALUES(?, ?)"));
        insertDepartment.addBindValue(QStringLiteral("D001"));
        insertDepartment.addBindValue(QStringLiteral("全科门诊"));
        if (!insertDepartment.exec()) {
            if (error) *error = QStringLiteral("创建示例科室失败：%1").arg(insertDepartment.lastError().text());
            return false;
        }
    }

    QSqlQuery patientCount(m_database);
    if (!patientCount.exec(QStringLiteral("SELECT COUNT(*) FROM Patient")) || !patientCount.next()) {
        if (error) *error = QStringLiteral("检查示例患者数据失败：%1").arg(patientCount.lastError().text());
        return false;
    }
    if (patientCount.value(0).toInt() == 0) {
        QSqlQuery insertPatient(m_database);
        insertPatient.prepare(QStringLiteral(
            "INSERT INTO Patient(ID, ID_CARD, NAME, SEX, DOB, HEIGHT, WEIGHT, MOBILEPHONE, AGE, CREATEDTIMESTAMP) "
            "VALUES(?, ?, ?, ?, ?, ?, ?, ?, ?, ?)"));
        const QString created = QDateTime::currentDateTime().toString(Qt::ISODate);
        const QList<QStringList> samples = {
            {QStringLiteral("P0001"), QStringLiteral("TEST000000000001"), QStringLiteral("张三"), QStringLiteral("0"), QStringLiteral("1998-05-12"), QStringLiteral("172.0"), QStringLiteral("65.0"), QStringLiteral("13800000001"), QStringLiteral("28")},
            {QStringLiteral("P0002"), QStringLiteral("TEST000000000002"), QStringLiteral("李四"), QStringLiteral("1"), QStringLiteral("2001-09-23"), QStringLiteral("160.0"), QStringLiteral("52.0"), QStringLiteral("13800000002"), QStringLiteral("25")},
            {QStringLiteral("P0003"), QStringLiteral("TEST000000000003"), QStringLiteral("王五"), QStringLiteral("0"), QStringLiteral("1989-02-08"), QStringLiteral("176.0"), QStringLiteral("72.0"), QStringLiteral("13800000003"), QStringLiteral("37")}
        };
        for (const QStringList &sample : samples) {
            for (int i = 0; i < sample.size(); ++i)
                insertPatient.bindValue(i, sample.at(i));
            insertPatient.bindValue(9, created);
            if (!insertPatient.exec()) {
                if (error) *error = QStringLiteral("创建示例患者失败：%1").arg(insertPatient.lastError().text());
                return false;
            }
        }
    }
    return true;
}

bool DatabaseManager::verifyLogin(const QString &username, const QString &password,
                                  QString *userId, QString *fullName, QString *error) const
{
    QSqlQuery query(m_database);
    query.prepare(QStringLiteral(
        "SELECT ID, FULLNAME FROM User WHERE USERNAME = :username AND PASSWORD = :password"));
    query.bindValue(QStringLiteral(":username"), username.trimmed());
    query.bindValue(QStringLiteral(":password"), passwordHash(password));

    if (!query.exec()) {
        if (error) *error = QStringLiteral("登录查询失败：%1").arg(query.lastError().text());
        return false;
    }
    if (!query.next())
        return false;

    if (userId) *userId = query.value(0).toString();
    if (fullName) *fullName = query.value(1).toString();
    return true;
}

bool DatabaseManager::addHistory(const QString &userId, const QString &event, QString *error) const
{
    if (userId.isEmpty())
        return true;

    QSqlQuery query(m_database);
    query.prepare(QStringLiteral(
        "INSERT INTO History(ID, USER_ID, EVENT, TIMESTAMP) VALUES(?, ?, ?, ?)"));
    query.addBindValue(QUuid::createUuid().toString(QUuid::WithoutBraces));
    query.addBindValue(userId);
    query.addBindValue(event);
    query.addBindValue(QDateTime::currentDateTime().toString(Qt::ISODate));
    if (!query.exec()) {
        if (error) *error = query.lastError().text();
        return false;
    }
    return true;
}

QSqlDatabase DatabaseManager::database() const
{
    return m_database;
}

QString DatabaseManager::databasePath() const
{
    return m_databasePath;
}
