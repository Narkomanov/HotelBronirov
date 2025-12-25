#include "database.h"

Database& Database::instance()
{
    static Database instance;
    return instance;
}

Database::Database(QObject* parent) : QObject(parent)
{
    m_db = QSqlDatabase::addDatabase("QODBC");
}

Database::~Database()
{
    closeDatabase();
}

bool Database::connectToDatabase()
{
    QString connectionString =
        "DRIVER={SQL Server};"
        "SERVER=NARKOMANOV;"
        "DATABASE=HotelBooking;"
        "Trusted_Connection=yes;";

    m_db.setDatabaseName(connectionString);

    if (!m_db.open()) {
        qDebug() << "Error opening database:" << m_db.lastError().text();
        return false;
    }

    qDebug() << "Connected to database successfully";
    return true;
}

void Database::closeDatabase()
{
    if (m_db.isOpen()) {
        m_db.close();
        qDebug() << "Database connection closed";
    }
}

QSqlDatabase Database::getDatabase()
{
    return m_db;
}

bool Database::executeQuery(const QString& query)
{
    QSqlQuery sqlQuery(m_db);

    if (!sqlQuery.exec(query)) {
        qDebug() << "Query error:" << sqlQuery.lastError().text();
        qDebug() << "Query:" << query;
        return false;
    }

    return true;
}

QSqlQuery Database::executeSelect(const QString& query)
{
    QSqlQuery sqlQuery(m_db);

    if (!sqlQuery.exec(query)) {
        qDebug() << "Select error:" << sqlQuery.lastError().text();
    }

    return sqlQuery;
}

bool Database::executePreparedQuery(const QString& query, const QVector<QVariant>& params)
{
    QSqlQuery sqlQuery(m_db);
    sqlQuery.prepare(query);

    for (int i = 0; i < params.size(); ++i) {
        sqlQuery.addBindValue(params.at(i));
    }

    if (!sqlQuery.exec()) {
        qDebug() << "Prepared query error:" << sqlQuery.lastError().text();
        qDebug() << "Query:" << query;
        return false;
    }

    return true;
}

QSqlQuery Database::executePreparedSelect(const QString& query, const QVector<QVariant>& params)
{
    QSqlQuery sqlQuery(m_db);
    sqlQuery.prepare(query);

    for (int i = 0; i < params.size(); ++i) {
        sqlQuery.addBindValue(params.at(i));
    }

    if (!sqlQuery.exec()) {
        qDebug() << "Prepared select error:" << sqlQuery.lastError().text();
        qDebug() << "Query:" << query;
    }

    return sqlQuery;
}

bool Database::beginTransaction()
{
    return m_db.transaction();
}

bool Database::commitTransaction()
{
    return m_db.commit();
}

bool Database::rollbackTransaction()
{
    return m_db.rollback();
}