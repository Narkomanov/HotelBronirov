#ifndef LOGINWINDOW_H
#define LOGINWINDOW_H

#include <QMainWindow>
#include "database.h"

namespace Ui {
    class LoginWindow;
}

class LoginWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit LoginWindow(QWidget* parent = nullptr);
    ~LoginWindow();

signals:
    void loginSuccess(const QString& email);

private slots:
    void onLoginButtonClicked();
    void onRegisterButtonClicked();
    void onShowRegisterForm();
    void onShowLoginForm();

private:
    Ui::LoginWindow* ui;
    Database& m_db;

    bool validateEmail(const QString& email);
    bool validatePassword(const QString& password);
    bool validateName(const QString& name);
    bool validatePhone(const QString& phone);
    QString normalizePhone(const QString& phone);
};

#endif