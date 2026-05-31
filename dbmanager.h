#ifndef DBMANAGER_H
#define DBMANAGER_H

#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>
#include <QVariant>
#include <QVector>
#include <QMap>

class DBManager {
private:
    DBManager();
    static DBManager* instance;
    QSqlDatabase db;
    QString lastError;

public:
    static DBManager* getInstance();
    bool connect();
    void disconnect();
    QString loginUser(const QString& username, const QString& password);
    QString getLastError() const;

    // ========== ДОБАВЬ ЭТУ СТРОКУ ==========
    void createTestData();
    // ======================================

    // Регистрация
    bool registerUser(const QString& username, const QString& password, const QString& role = "user");

    // CRUD для клиентов
    QVector<QMap<QString, QVariant>> getAllClients();
    bool addClient(const QString& name, const QString& activityType, const QString& address, const QString& phone);
    bool updateClient(int id, const QString& name, const QString& activityType, const QString& address, const QString& phone);
    bool deleteClient(int id);

    // CRUD для услуг
    QVector<QMap<QString, QVariant>> getAllServices();
    bool addService(const QString& description, double fixedCost);
    bool updateService(int id, const QString& description, double fixedCost);
    bool deleteService(int id);

    // CRUD для сделок
    QVector<QMap<QString, QVariant>> getAllDeals();
    bool addDeal(int clientId, double subtotal, double discount, double totalAmount);
    bool deleteDeal(int id);
};

#endif // DBMANAGER_H
