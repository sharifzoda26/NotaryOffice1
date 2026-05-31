#include "mainwindow.h"
#include "dbmanager.h"
#include <QMessageBox>
#include <QInputDialog>
#include <QRegularExpression>
#include <QDate>
#include <QDebug>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle("Нотариальная контора");
    resize(400, 300);

    centralWidget = new QWidget(this);
    mainLayout = new QVBoxLayout(centralWidget);
    setCentralWidget(centralWidget);

    // ==================== ФОРМА ЛОГИНА ====================
    loginWidget = new QWidget();
    QVBoxLayout* loginLayout = new QVBoxLayout(loginWidget);

    loginLayout->addWidget(new QLabel("Нотариальная контора"));
    loginLayout->addWidget(new QLabel("Логин:"));
    loginEdit = new QLineEdit();
    loginLayout->addWidget(loginEdit);

    loginLayout->addWidget(new QLabel("Пароль:"));
    passwordEdit = new QLineEdit();
    passwordEdit->setEchoMode(QLineEdit::Password);
    loginLayout->addWidget(passwordEdit);

    loginButton = new QPushButton("Войти");
    loginLayout->addWidget(loginButton);

    registerButton = new QPushButton("Регистрация");
    loginLayout->addWidget(registerButton);

    errorLabel = new QLabel();
    errorLabel->setStyleSheet("color: red;");
    loginLayout->addWidget(errorLabel);

    loginLayout->addStretch();

    // ==================== ГЛАВНОЕ ОКНО ====================
    appWidget = new QWidget();
    QVBoxLayout* appLayout = new QVBoxLayout(appWidget);

    // Верхняя панель
    QHBoxLayout* topLayout = new QHBoxLayout();
    infoLabel = new QLabel();
    topLayout->addWidget(infoLabel);
    topLayout->addStretch();
    refreshButton = new QPushButton("Обновить");
    logoutButton = new QPushButton("Выйти");
    topLayout->addWidget(refreshButton);
    topLayout->addWidget(logoutButton);
    appLayout->addLayout(topLayout);

    // Таблицы
    setupTables();

    // Кнопки CRUD
    QHBoxLayout* btnLayout1 = new QHBoxLayout();
    btnLayout1->addWidget(new QLabel("Клиенты:"));
    btnAddClient = new QPushButton("Добавить");
    btnEditClient = new QPushButton("Редактировать");
    btnDeleteClient = new QPushButton("Удалить");
    btnLayout1->addWidget(btnAddClient);
    btnLayout1->addWidget(btnEditClient);
    btnLayout1->addWidget(btnDeleteClient);
    appLayout->addLayout(btnLayout1);
    appLayout->addWidget(tableClients);

    QHBoxLayout* btnLayout2 = new QHBoxLayout();
    btnLayout2->addWidget(new QLabel("Услуги:"));
    btnAddService = new QPushButton("Добавить");
    btnEditService = new QPushButton("Редактировать");
    btnDeleteService = new QPushButton("Удалить");
    btnLayout2->addWidget(btnAddService);
    btnLayout2->addWidget(btnEditService);
    btnLayout2->addWidget(btnDeleteService);
    appLayout->addLayout(btnLayout2);
    appLayout->addWidget(tableServices);

    QHBoxLayout* btnLayout3 = new QHBoxLayout();
    btnLayout3->addWidget(new QLabel("Сделки:"));
    btnAddDeal = new QPushButton("Добавить");
    btnDeleteDeal = new QPushButton("Удалить");
    btnLayout3->addWidget(btnAddDeal);
    btnLayout3->addWidget(btnDeleteDeal);
    appLayout->addLayout(btnLayout3);
    appLayout->addWidget(tableDeals);

    // Добавляем виджеты
    mainLayout->addWidget(loginWidget);
    mainLayout->addWidget(appWidget);

    // Подключаем сигналы
    connect(loginButton, &QPushButton::clicked, this, &MainWindow::onLogin);
    connect(registerButton, &QPushButton::clicked, this, &MainWindow::onRegister);
    connect(logoutButton, &QPushButton::clicked, this, &MainWindow::onLogout);
    connect(refreshButton, &QPushButton::clicked, this, &MainWindow::refreshAllTables);

    connect(btnAddClient, &QPushButton::clicked, this, &MainWindow::onAddClient);
    connect(btnEditClient, &QPushButton::clicked, this, &MainWindow::onEditClient);
    connect(btnDeleteClient, &QPushButton::clicked, this, &MainWindow::onDeleteClient);

    connect(btnAddService, &QPushButton::clicked, this, &MainWindow::onAddService);
    connect(btnEditService, &QPushButton::clicked, this, &MainWindow::onEditService);
    connect(btnDeleteService, &QPushButton::clicked, this, &MainWindow::onDeleteService);

    connect(btnAddDeal, &QPushButton::clicked, this, &MainWindow::onAddDeal);
    connect(btnDeleteDeal, &QPushButton::clicked, this, &MainWindow::onDeleteDeal);

    showLoginForm();

    // Подключаемся к БД
    if (!DBManager::getInstance()->connect()) {
        errorLabel->setText("Ошибка подключения к БД!");
    } else {
        errorLabel->setText("Готово к авторизации");
    }
}

MainWindow::~MainWindow()
{
    DBManager::getInstance()->disconnect();
}

void MainWindow::showLoginForm()
{
    loginWidget->setVisible(true);
    appWidget->setVisible(false);
    resize(400, 350);
}

void MainWindow::showMainApp()
{
    loginWidget->setVisible(false);
    appWidget->setVisible(true);
    resize(1000, 700);
    infoLabel->setText("Вы вошли как: " + currentUserRole);

    bool isAdmin = (currentUserRole == "admin");
    btnAddClient->setVisible(isAdmin);
    btnEditClient->setVisible(isAdmin);
    btnDeleteClient->setVisible(isAdmin);
    btnAddService->setVisible(isAdmin);
    btnEditService->setVisible(isAdmin);
    btnDeleteService->setVisible(isAdmin);
    btnAddDeal->setVisible(isAdmin);
    btnDeleteDeal->setVisible(isAdmin);

    refreshAllTables();
}

void MainWindow::setupTables()
{
    tableClients = new QTableWidget();
    tableClients->setColumnCount(4);
    tableClients->setHorizontalHeaderLabels({"ID", "Название", "Вид деятельности", "Телефон"});
    tableClients->setSelectionBehavior(QAbstractItemView::SelectRows);

    tableServices = new QTableWidget();
    tableServices->setColumnCount(3);
    tableServices->setHorizontalHeaderLabels({"ID", "Описание", "Стоимость (руб)"});
    tableServices->setSelectionBehavior(QAbstractItemView::SelectRows);

    tableDeals = new QTableWidget();
    tableDeals->setColumnCount(4);
    tableDeals->setHorizontalHeaderLabels({"ID", "Клиент", "Дата", "Сумма"});
    tableDeals->setSelectionBehavior(QAbstractItemView::SelectRows);
}

void MainWindow::loadClients()
{
    auto clients = DBManager::getInstance()->getAllClients();
    tableClients->setRowCount(clients.size());

    for (int i = 0; i < clients.size(); ++i) {
        tableClients->setItem(i, 0, new QTableWidgetItem(QString::number(clients[i]["id"].toInt())));
        tableClients->setItem(i, 1, new QTableWidgetItem(clients[i]["name"].toString()));
        tableClients->setItem(i, 2, new QTableWidgetItem(clients[i]["activity_type"].toString()));
        tableClients->setItem(i, 3, new QTableWidgetItem(clients[i]["phone"].toString()));
    }
}

void MainWindow::loadServices()
{
    auto services = DBManager::getInstance()->getAllServices();
    tableServices->setRowCount(services.size());

    for (int i = 0; i < services.size(); ++i) {
        tableServices->setItem(i, 0, new QTableWidgetItem(QString::number(services[i]["id"].toInt())));
        tableServices->setItem(i, 1, new QTableWidgetItem(services[i]["description"].toString()));
        tableServices->setItem(i, 2, new QTableWidgetItem(QString::number(services[i]["fixed_cost"].toDouble())));
    }
}

void MainWindow::loadDeals()
{
    auto deals = DBManager::getInstance()->getAllDeals();
    tableDeals->setRowCount(deals.size());

    for (int i = 0; i < deals.size(); ++i) {
        tableDeals->setItem(i, 0, new QTableWidgetItem(QString::number(deals[i]["id"].toInt())));
        tableDeals->setItem(i, 1, new QTableWidgetItem(deals[i]["client_name"].toString()));
        tableDeals->setItem(i, 2, new QTableWidgetItem(deals[i]["deal_date"].toString()));
        tableDeals->setItem(i, 3, new QTableWidgetItem(QString::number(deals[i]["total_amount"].toDouble())));
    }
}

void MainWindow::refreshAllTables()
{
    loadClients();
    loadServices();
    loadDeals();
}

// ==================== АВТОРИЗАЦИЯ ====================
void MainWindow::onLogin()
{
    QString username = loginEdit->text();
    QString password = passwordEdit->text();

    if (username.isEmpty() || password.isEmpty()) {
        errorLabel->setText("Введите логин и пароль!");
        return;
    }

    QString role = DBManager::getInstance()->loginUser(username, password);

    if (role.isEmpty()) {
        errorLabel->setText("Неверный логин или пароль!");
        return;
    }

    currentUserRole = role;
    showMainApp();
}

void MainWindow::onRegister()
{
    QString username = QInputDialog::getText(this, "Регистрация", "Введите логин:");
    if (username.isEmpty()) return;

    QString password = QInputDialog::getText(this, "Регистрация",
                                             "Введите пароль (не менее 8 символов, цифра, заглавная буква, спецсимвол @$!%*?&):");

    if (password.isEmpty()) return;

    QRegularExpression passwordRegex("^(?=.*[A-Z])(?=.*\\d)(?=.*[@$!%*?&])[A-Za-z\\d@$!%*?&]{8,}$");
    if (!passwordRegex.match(password).hasMatch()) {
        QMessageBox::warning(this, "Ошибка",
                             "Пароль слишком простой!\n\nТребования:\n"
                             "- длина не менее 8 символов\n"
                             "- хотя бы одна цифра\n"
                             "- хотя бы одна заглавная буква\n"
                             "- хотя бы один спецсимвол (@$!%*?&)");
        return;
    }

    if (DBManager::getInstance()->registerUser(username, password)) {
        QMessageBox::information(this, "Успех", "Регистрация успешна! Теперь войдите.");
    } else {
        QMessageBox::warning(this, "Ошибка", "Пользователь с таким логином уже существует!");
    }
}

void MainWindow::onLogout()
{
    currentUserRole = "";
    loginEdit->clear();
    passwordEdit->clear();
    errorLabel->clear();
    showLoginForm();
}

// ==================== CRUD КЛИЕНТЫ ====================
void MainWindow::onAddClient()
{
    qDebug() << "=== ДОБАВЛЕНИЕ КЛИЕНТА ===";

    QString name = QInputDialog::getText(this, "Новый клиент", "Название:");
    if (name.isEmpty()) return;

    QString activity = QInputDialog::getText(this, "Новый клиент", "Вид деятельности:");
    QString phone = QInputDialog::getText(this, "Новый клиент", "Телефон:");

    bool result = DBManager::getInstance()->addClient(name, activity, "", phone);
    qDebug() << "Результат:" << result;

    if (result) {
        refreshAllTables();
        QMessageBox::information(this, "Успех", "Клиент добавлен!");
    } else {
        QMessageBox::warning(this, "Ошибка", "Не удалось добавить клиента!\n" + DBManager::getInstance()->getLastError());
    }
}

void MainWindow::onEditClient()
{
    int row = tableClients->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "Внимание", "Выберите клиента!");
        return;
    }

    int id = tableClients->item(row, 0)->text().toInt();
    QString name = QInputDialog::getText(this, "Редактирование", "Новое название:", QLineEdit::Normal, tableClients->item(row, 1)->text());
    if (name.isEmpty()) return;
    QString activity = QInputDialog::getText(this, "Редактирование", "Вид деятельности:", QLineEdit::Normal, tableClients->item(row, 2)->text());
    QString phone = QInputDialog::getText(this, "Редактирование", "Телефон:", QLineEdit::Normal, tableClients->item(row, 3)->text());

    if (DBManager::getInstance()->updateClient(id, name, activity, "", phone)) {
        refreshAllTables();
        QMessageBox::information(this, "Успех", "Клиент обновлён!");
    }
}

void MainWindow::onDeleteClient()
{
    int row = tableClients->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "Внимание", "Выберите клиента!");
        return;
    }

    int id = tableClients->item(row, 0)->text().toInt();
    if (QMessageBox::question(this, "Подтверждение", "Удалить клиента?") == QMessageBox::Yes) {
        if (DBManager::getInstance()->deleteClient(id)) {
            refreshAllTables();
            QMessageBox::information(this, "Успех", "Клиент удалён!");
        }
    }
}

// ==================== CRUD УСЛУГИ ====================
void MainWindow::onAddService()
{
    QString description = QInputDialog::getText(this, "Новая услуга", "Описание:");
    if (description.isEmpty()) return;
    double cost = QInputDialog::getDouble(this, "Новая услуга", "Стоимость:", 0, 0, 100000);

    if (DBManager::getInstance()->addService(description, cost)) {
        refreshAllTables();
        QMessageBox::information(this, "Успех", "Услуга добавлена!");
    }
}

void MainWindow::onEditService()
{
    int row = tableServices->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "Внимание", "Выберите услугу!");
        return;
    }

    int id = tableServices->item(row, 0)->text().toInt();
    QString desc = QInputDialog::getText(this, "Редактирование", "Новое описание:", QLineEdit::Normal, tableServices->item(row, 1)->text());
    double cost = QInputDialog::getDouble(this, "Редактирование", "Новая стоимость:", tableServices->item(row, 2)->text().toDouble(), 0, 100000);

    if (DBManager::getInstance()->updateService(id, desc, cost)) {
        refreshAllTables();
        QMessageBox::information(this, "Успех", "Услуга обновлена!");
    }
}

void MainWindow::onDeleteService()
{
    int row = tableServices->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "Внимание", "Выберите услугу!");
        return;
    }

    int id = tableServices->item(row, 0)->text().toInt();
    if (QMessageBox::question(this, "Подтверждение", "Удалить услугу?") == QMessageBox::Yes) {
        if (DBManager::getInstance()->deleteService(id)) {
            refreshAllTables();
            QMessageBox::information(this, "Успех", "Услуга удалена!");
        }
    }
}

// ==================== CRUD СДЕЛКИ ====================
void MainWindow::onAddDeal()
{
    auto clients = DBManager::getInstance()->getAllClients();
    if (clients.isEmpty()) {
        QMessageBox::warning(this, "Ошибка", "Сначала добавьте клиентов!");
        return;
    }

    QStringList clientNames;
    for (const auto& c : clients) {
        clientNames << c["name"].toString();
    }

    bool ok;
    QString clientName = QInputDialog::getItem(this, "Новая сделка", "Клиент:", clientNames, 0, false, &ok);
    if (!ok) return;

    int clientId = -1;
    for (const auto& c : clients) {
        if (c["name"].toString() == clientName) {
            clientId = c["id"].toInt();
            break;
        }
    }

    double amount = QInputDialog::getDouble(this, "Новая сделка", "Сумма:", 0, 0, 1000000);

    if (DBManager::getInstance()->addDeal(clientId, amount, 0, amount)) {
        refreshAllTables();
        QMessageBox::information(this, "Успех", "Сделка добавлена!");
    }
}

void MainWindow::onDeleteDeal()
{
    int row = tableDeals->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "Внимание", "Выберите сделку!");
        return;
    }

    int id = tableDeals->item(row, 0)->text().toInt();
    if (QMessageBox::question(this, "Подтверждение", "Удалить сделку?") == QMessageBox::Yes) {
        if (DBManager::getInstance()->deleteDeal(id)) {
            refreshAllTables();
            QMessageBox::information(this, "Успех", "Сделка удалена!");
        }
    }
}
