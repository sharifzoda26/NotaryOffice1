#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QPushButton>
#include <QLabel>
#include <QLineEdit>
#include <QTextEdit>
#include <QTableWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QWidget>
#include <QComboBox>
#include <QSpinBox>
#include <QDoubleSpinBox>

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onLogin();
    void onRegister();
    void onLogout();
    void onAddClient();
    void onEditClient();
    void onDeleteClient();
    void onAddService();
    void onEditService();
    void onDeleteService();
    void onAddDeal();
    void onDeleteDeal();
    void refreshAllTables();

private:
    QWidget* centralWidget;
    QVBoxLayout* mainLayout;

    // Форма логина
    QWidget* loginWidget;
    QLineEdit* loginEdit;
    QLineEdit* passwordEdit;
    QPushButton* loginButton;
    QPushButton* registerButton;
    QLabel* errorLabel;

    // Главное окно
    QWidget* appWidget;
    QLabel* infoLabel;
    QPushButton* logoutButton;
    QPushButton* refreshButton;

    // Таблицы
    QTableWidget* tableClients;
    QTableWidget* tableServices;
    QTableWidget* tableDeals;

    // Кнопки CRUD
    QPushButton* btnAddClient;
    QPushButton* btnEditClient;
    QPushButton* btnDeleteClient;
    QPushButton* btnAddService;
    QPushButton* btnEditService;
    QPushButton* btnDeleteService;
    QPushButton* btnAddDeal;
    QPushButton* btnDeleteDeal;

    QString currentUserRole;

    void showLoginForm();
    void showMainApp();
    void setupTables();
    void loadClients();
    void loadServices();
    void loadDeals();
};

#endif // MAINWINDOW_H
