#include "dbmanager.h"
#include <QDate>
#include <QDebug>
#include <QSqlError>

DBManager* DBManager::instance = nullptr;

DBManager::DBManager() {}

DBManager* DBManager::getInstance() {
    if (!instance) {
        instance = new DBManager();
    }
    return instance;
}

bool DBManager::connect() {
    db = QSqlDatabase::addDatabase("QPSQL");
    db.setHostName("localhost");
    db.setPort(5432);
    db.setDatabaseName("notary_office");
    db.setUserName("postgres");
    db.setPassword("1234");

    if (!db.open()) {
        lastError = db.lastError().text();
        qDebug() << "Ошибка подключения:" << lastError;
        return false;
    }

    qDebug() << "Подключено к PostgreSQL!";

    // Создаём таблицы и заполняем тестовыми данными
    createTestData();

    return true;
}

void DBManager::createTestData() {
    qDebug() << "Проверка и создание тестовых данных...";

    // 1. Таблица users
    QSqlQuery q(db);
    q.exec("CREATE TABLE IF NOT EXISTS users ("
           "id SERIAL PRIMARY KEY,"
           "username VARCHAR(50) UNIQUE NOT NULL,"
           "password_hash VARCHAR(255) NOT NULL,"
           "role VARCHAR(20) DEFAULT 'user')");

    q.prepare("INSERT INTO users (username, password_hash, role) VALUES ($1, $2, $3) ON CONFLICT (username) DO NOTHING");
    q.bindValue(0, "admin");
    q.bindValue(1, "admin123");
    q.bindValue(2, "admin");
    q.exec();

    // 2. Таблица clients
    q.exec("CREATE TABLE IF NOT EXISTS clients ("
           "id SERIAL PRIMARY KEY,"
           "name VARCHAR(200) NOT NULL,"
           "activity_type VARCHAR(100),"
           "address TEXT,"
           "phone VARCHAR(20))");

    QSqlQuery insertClient(db);
    insertClient.prepare("INSERT INTO clients (name, activity_type, phone) VALUES ($1, $2, $3) ON CONFLICT (id) DO NOTHING");

    insertClient.bindValue(0, "ООО Ромашка");
    insertClient.bindValue(1, "Торговля");
    insertClient.bindValue(2, "+7(495)123-45-67");
    insertClient.exec();

    insertClient.bindValue(0, "АО ТехноСервис");
    insertClient.bindValue(1, "IT-услуги");
    insertClient.bindValue(2, "+7(812)987-65-43");
    insertClient.exec();

    insertClient.bindValue(0, "ООО Новый Клиент");
    insertClient.bindValue(1, "Консалтинг");
    insertClient.bindValue(2, "+7(916)111-22-33");
    insertClient.exec();

    // 3. Таблица services
    q.exec("CREATE TABLE IF NOT EXISTS services ("
           "id SERIAL PRIMARY KEY,"
           "description TEXT,"
           "fixed_cost NUMERIC(10,2) NOT NULL)");

    QSqlQuery insertService(db);
    insertService.prepare("INSERT INTO services (description, fixed_cost) VALUES ($1, $2) ON CONFLICT (id) DO NOTHING");

    insertService.bindValue(0, "Консультация нотариуса");
    insertService.bindValue(1, 1000);
    insertService.exec();

    insertService.bindValue(0, "Свидетельство подписи");
    insertService.bindValue(1, 500);
    insertService.exec();

    insertService.bindValue(0, "Заверение договора купли-продажи");
    insertService.bindValue(1, 3000);
    insertService.exec();

    insertService.bindValue(0, "Нотариальная доверенность");
    insertService.bindValue(1, 1500);
    insertService.exec();

    // 4. Таблица deals
    q.exec("CREATE TABLE IF NOT EXISTS deals ("
           "id SERIAL PRIMARY KEY,"
           "client_id INTEGER REFERENCES clients(id) ON DELETE CASCADE,"
           "deal_date DATE NOT NULL DEFAULT CURRENT_DATE,"
           "subtotal NUMERIC(10,2) DEFAULT 0,"
           "discount NUMERIC(10,2) DEFAULT 0,"
           "total_amount NUMERIC(10,2) DEFAULT 0,"
           "commission NUMERIC(10,2) DEFAULT 0)");

    qDebug() << "Тестовые данные созданы!";
}

void DBManager::disconnect() {
    if (db.isOpen()) {
        db.close();
    }
}

QString DBManager::getLastError() const {
    return lastError;
}

// ==================== АВТОРИЗАЦИЯ ====================
QString DBManager::loginUser(const QString& username, const QString& password) {
    QSqlQuery q(db);
    q.prepare("SELECT role FROM users WHERE username = $1 AND password_hash = $2");
    q.bindValue(0, username);
    q.bindValue(1, password);

    if (!q.exec()) {
        lastError = q.lastError().text();
        return "";
    }

    if (q.next()) {
        return q.value(0).toString();
    }
    return "";
}

bool DBManager::registerUser(const QString& username, const QString& password, const QString& role) {
    QSqlQuery q(db);
    q.prepare("INSERT INTO users (username, password_hash, role) VALUES ($1, $2, $3)");
    q.bindValue(0, username);
    q.bindValue(1, password);
    q.bindValue(2, role);

    if (!q.exec()) {
        lastError = q.lastError().text();
        return false;
    }
    return true;
}

// ==================== КЛИЕНТЫ ====================
QVector<QMap<QString, QVariant>> DBManager::getAllClients() {
    QVector<QMap<QString, QVariant>> clients;
    QSqlQuery q("SELECT id, name, activity_type, address, phone FROM clients ORDER BY id", db);

    while (q.next()) {
        QMap<QString, QVariant> client;
        client["id"] = q.value(0);
        client["name"] = q.value(1);
        client["activity_type"] = q.value(2);
        client["address"] = q.value(3);
        client["phone"] = q.value(4);
        clients.append(client);
    }
    return clients;
}

bool DBManager::addClient(const QString& name, const QString& activityType, const QString& address, const QString& phone) {
    qDebug() << "=== ДОБАВЛЕНИЕ КЛИЕНТА ===";
    qDebug() << "name:" << name;
    qDebug() << "activity:" << activityType;
    qDebug() << "phone:" << phone;

    QSqlQuery q(db);
    q.prepare("INSERT INTO clients (name, activity_type, address, phone) VALUES ($1, $2, $3, $4)");
    q.bindValue(0, name);
    q.bindValue(1, activityType);
    q.bindValue(2, address);
    q.bindValue(3, phone);

    if (!q.exec()) {
        lastError = q.lastError().text();
        qDebug() << "ОШИБКА:" << lastError;
        return false;
    }

    qDebug() << "Клиент успешно добавлен!";
    return true;
}

bool DBManager::updateClient(int id, const QString& name, const QString& activityType, const QString& address, const QString& phone) {
    QSqlQuery q(db);
    q.prepare("UPDATE clients SET name=$1, activity_type=$2, address=$3, phone=$4 WHERE id=$5");
    q.bindValue(0, name);
    q.bindValue(1, activityType);
    q.bindValue(2, address);
    q.bindValue(3, phone);
    q.bindValue(4, id);

    if (!q.exec()) {
        lastError = q.lastError().text();
        return false;
    }
    return true;
}

bool DBManager::deleteClient(int id) {
    QSqlQuery q(db);
    q.prepare("DELETE FROM clients WHERE id=$1");
    q.bindValue(0, id);

    if (!q.exec()) {
        lastError = q.lastError().text();
        return false;
    }
    return true;
}

// ==================== УСЛУГИ ====================
QVector<QMap<QString, QVariant>> DBManager::getAllServices() {
    QVector<QMap<QString, QVariant>> services;
    QSqlQuery q("SELECT id, description, fixed_cost FROM services ORDER BY id", db);

    while (q.next()) {
        QMap<QString, QVariant> service;
        service["id"] = q.value(0);
        service["description"] = q.value(1);
        service["fixed_cost"] = q.value(2);
        services.append(service);
    }
    return services;
}

bool DBManager::addService(const QString& description, double fixedCost) {
    QSqlQuery q(db);
    q.prepare("INSERT INTO services (description, fixed_cost) VALUES ($1, $2)");
    q.bindValue(0, description);
    q.bindValue(1, fixedCost);

    if (!q.exec()) {
        lastError = q.lastError().text();
        return false;
    }
    return true;
}

bool DBManager::updateService(int id, const QString& description, double fixedCost) {
    QSqlQuery q(db);
    q.prepare("UPDATE services SET description=$1, fixed_cost=$2 WHERE id=$3");
    q.bindValue(0, description);
    q.bindValue(1, fixedCost);
    q.bindValue(2, id);

    if (!q.exec()) {
        lastError = q.lastError().text();
        return false;
    }
    return true;
}

bool DBManager::deleteService(int id) {
    QSqlQuery q(db);
    q.prepare("DELETE FROM services WHERE id=$1");
    q.bindValue(0, id);

    if (!q.exec()) {
        lastError = q.lastError().text();
        return false;
    }
    return true;
}

// ==================== СДЕЛКИ ====================
QVector<QMap<QString, QVariant>> DBManager::getAllDeals() {
    QVector<QMap<QString, QVariant>> deals;
    QSqlQuery q(db);
    q.prepare("SELECT d.id, c.name, d.deal_date, d.subtotal, d.discount, d.total_amount, d.commission "
              "FROM deals d JOIN clients c ON d.client_id = c.id ORDER BY d.id");

    if (!q.exec()) {
        lastError = q.lastError().text();
        return deals;
    }

    while (q.next()) {
        QMap<QString, QVariant> deal;
        deal["id"] = q.value(0);
        deal["client_name"] = q.value(1);
        deal["deal_date"] = q.value(2);
        deal["subtotal"] = q.value(3);
        deal["discount"] = q.value(4);
        deal["total_amount"] = q.value(5);
        deal["commission"] = q.value(6);
        deals.append(deal);
    }
    return deals;
}

bool DBManager::addDeal(int clientId, double subtotal, double discount, double totalAmount) {
    QString currentDate = QDate::currentDate().toString("yyyy-MM-dd");
    QSqlQuery q(db);
    q.prepare("INSERT INTO deals (client_id, deal_date, subtotal, discount, total_amount, commission) "
              "VALUES ($1, $2, $3, $4, $5, $6)");
    q.bindValue(0, clientId);
    q.bindValue(1, currentDate);
    q.bindValue(2, subtotal);
    q.bindValue(3, discount);
    q.bindValue(4, totalAmount);
    q.bindValue(5, totalAmount);

    if (!q.exec()) {
        lastError = q.lastError().text();
        return false;
    }
    return true;
}

bool DBManager::deleteDeal(int id) {
    QSqlQuery q(db);
    q.prepare("DELETE FROM deals WHERE id=$1");
    q.bindValue(0, id);

    if (!q.exec()) {
        lastError = q.lastError().text();
        return false;
    }
    return true;
}
