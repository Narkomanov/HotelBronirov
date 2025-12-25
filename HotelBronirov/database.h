#ifndef DATABASE_H
#define DATABASE_H

#include <QObject>
#include <QtSql>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>

class Database : public QObject
{
    Q_OBJECT

public:
    static Database& instance();

    bool connectToDatabase();
    void closeDatabase();
    QSqlDatabase getDatabase();

    bool executeQuery(const QString& query);
    QSqlQuery executeSelect(const QString& query);

    bool executePreparedQuery(const QString& query, const QVector<QVariant>& params);
    QSqlQuery executePreparedSelect(const QString& query, const QVector<QVariant>& params);

    bool beginTransaction();
    bool commitTransaction();
    bool rollbackTransaction();

private:
    explicit Database(QObject* parent = nullptr);
    ~Database();

    Database(const Database&) = delete;
    Database& operator=(const Database&) = delete;

    QSqlDatabase m_db;
};

#endif