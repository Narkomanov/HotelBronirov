#include "loginwindow.h"
#include "ui_loginwindow.h"
#include <QMessageBox>
#include <QRegularExpression>
#include <QRegularExpressionValidator>
#include <QSqlQuery>

LoginWindow::LoginWindow(QWidget* parent)
    : QMainWindow(parent)
    , ui(new Ui::LoginWindow)
    , m_db(Database::instance())
{
    ui->setupUi(this);

    setStyleSheet(R"(
        QMainWindow {
            background-color: #f5f5f5;
        }
        QGroupBox {
            font-weight: bold;
            border: 1px solid #ccc;
            border-radius: 5px;
            margin-top: 10px;
            padding-top: 10px;
            background-color: white;
            color: black;
        }
        QGroupBox::title {
            subcontrol-origin: margin;
            left: 10px;
            padding: 0 5px 0 5px;
            color: black;
        }
        QPushButton {
            background-color: #4a86e8;
            color: white;
            border: none;
            padding: 8px 16px;
            border-radius: 4px;
            font-weight: normal;
        }
        QPushButton:hover {
            background-color: #3a76d8;
        }
        QLineEdit {
            padding: 8px;
            border: 1px solid #ccc;
            border-radius: 3px;
            background-color: white;
            color: black;
        }
        QLabel {
            color: black;
        }
    )");

    connect(ui->loginButton, &QPushButton::clicked, this, &LoginWindow::onLoginButtonClicked);
    connect(ui->registerButton, &QPushButton::clicked, this, &LoginWindow::onRegisterButtonClicked);
    connect(ui->showRegisterButton, &QPushButton::clicked, this, &LoginWindow::onShowRegisterForm);
    connect(ui->showLoginButton, &QPushButton::clicked, this, &LoginWindow::onShowLoginForm);

    QRegularExpression emailRegex(R"(^[a-zA-Z0-9._%+-]+@[a-zA-Z0-9.-]+\.[a-zA-Z]{2,}$)");
    QRegularExpressionValidator* emailValidator = new QRegularExpressionValidator(emailRegex, this);
    ui->loginEmailEdit->setValidator(emailValidator);
    ui->registerEmailEdit->setValidator(emailValidator);

    QRegularExpression phoneRegex(R"(^(\+7|8)[\s\-]?\(?\d{3}\)?[\s\-]?\d{3}[\s\-]?\d{2}[\s\-]?\d{2}$)");
    QRegularExpressionValidator* phoneValidator = new QRegularExpressionValidator(phoneRegex, this);
    ui->registerPhoneEdit->setValidator(phoneValidator);

    ui->stackedWidget->setCurrentIndex(0);
}

LoginWindow::~LoginWindow()
{
    delete ui;
}

bool LoginWindow::validateEmail(const QString& email)
{
    QRegularExpression regex(R"(^[a-zA-Z0-9._%+-]+@[a-zA-Z0-9.-]+\.[a-zA-Z]{2,}$)");
    return regex.match(email).hasMatch();
}

bool LoginWindow::validatePassword(const QString& password)
{
    return password.length() >= 6;
}

bool LoginWindow::validateName(const QString& name)
{
    return name.length() >= 2 && name.length() <= 50;
}

bool LoginWindow::validatePhone(const QString& phone)
{
    if (phone.isEmpty()) {
        return true;
    }

    QString cleanedPhone = phone;
    cleanedPhone.remove(QRegularExpression("[\\s\\-\\(\\)]"));

    QRegularExpression regex(R"(^(\+7|8)\d{10}$)");
    return regex.match(cleanedPhone).hasMatch();
}

QString LoginWindow::normalizePhone(const QString& phone)
{
    if (phone.isEmpty()) {
        return "";
    }

    QString normalized = phone;
    normalized.remove(QRegularExpression("[^\\d]"));

    if (normalized.startsWith("8") && normalized.length() == 11) {
        normalized = "7" + normalized.mid(1);
    }

    if (normalized.startsWith("7") && normalized.length() == 11) {
        normalized = "7" + normalized.mid(1);
    }

    if (normalized.length() == 11) {
        return QString("+7(%1)%2-%3-%4")
            .arg(normalized.mid(1, 3))
            .arg(normalized.mid(4, 3))
            .arg(normalized.mid(7, 2))
            .arg(normalized.mid(9, 2));
    }

    return phone;
}

void LoginWindow::onLoginButtonClicked()
{
    QString email = ui->loginEmailEdit->text().trimmed();
    QString password = ui->loginPasswordEdit->text();

    if (email.isEmpty() || password.isEmpty()) {
        QMessageBox::warning(this, "Ошибка", "Введите email и пароль");
        return;
    }

    if (!validateEmail(email)) {
        QMessageBox::warning(this, "Ошибка", "Введите корректный email");
        return;
    }

    QString query = "SELECT id, first_name, last_name FROM Clients WHERE email = ? AND password_hash = CONVERT(VARBINARY(64), HASHBYTES('SHA2_256', ?))";

    QVector<QVariant> params;
    params << email << password;

    QSqlQuery result = m_db.executePreparedSelect(query, params);

    if (result.next()) {
        int clientId = result.value("id").toInt();
        QString firstName = result.value("first_name").toString();
        QString lastName = result.value("last_name").toString();

        QMessageBox::information(this, "Успех",
            QString("Добро пожаловать, %1 %2!").arg(firstName).arg(lastName));

        emit loginSuccess(email);
        this->close();
    }
    else {
        QMessageBox::critical(this, "Ошибка", "Неверный email или пароль");
    }
}

void LoginWindow::onRegisterButtonClicked()
{
    QString email = ui->registerEmailEdit->text().trimmed();
    QString password = ui->registerPasswordEdit->text();
    QString confirmPassword = ui->registerConfirmPasswordEdit->text();
    QString firstName = ui->registerFirstNameEdit->text().trimmed();
    QString lastName = ui->registerLastNameEdit->text().trimmed();
    QString phone = ui->registerPhoneEdit->text().trimmed();

    if (email.isEmpty() || password.isEmpty() || firstName.isEmpty() || lastName.isEmpty()) {
        QMessageBox::warning(this, "Ошибка", "Заполните все обязательные поля");
        return;
    }

    if (!validateEmail(email)) {
        QMessageBox::warning(this, "Ошибка", "Введите корректный email");
        return;
    }

    if (!validatePassword(password)) {
        QMessageBox::warning(this, "Ошибка", "Пароль должен содержать минимум 6 символов");
        return;
    }

    if (password != confirmPassword) {
        QMessageBox::warning(this, "Ошибка", "Пароли не совпадают");
        return;
    }

    if (!validateName(firstName) || !validateName(lastName)) {
        QMessageBox::warning(this, "Ошибка", "Имя и фамилия должны содержать от 2 до 50 символов");
        return;
    }

    if (!validatePhone(phone)) {
        QMessageBox::warning(this, "Ошибка",
            "Введите корректный номер телефона\n"
            "Форматы: +7(999)999-99-99, 8(999)999-99-99, 89999999999");
        return;
    }

    QString checkQuery = "SELECT id FROM Clients WHERE email = ?";
    QVector<QVariant> checkParams;
    checkParams << email;

    QSqlQuery checkResult = m_db.executePreparedSelect(checkQuery, checkParams);
    if (checkResult.next()) {
        QMessageBox::warning(this, "Ошибка", "Пользователь с таким email уже существует");
        return;
    }

    if (!phone.isEmpty()) {
        QString normalizedPhone = normalizePhone(phone);
        QString checkPhoneQuery = "SELECT id FROM Clients WHERE phone = ?";
        QVector<QVariant> checkPhoneParams;
        checkPhoneParams << normalizedPhone;

        QSqlQuery checkPhoneResult = m_db.executePreparedSelect(checkPhoneQuery, checkPhoneParams);
        if (checkPhoneResult.next()) {
            QMessageBox::warning(this, "Ошибка", "Пользователь с таким номером телефона уже существует");
            return;
        }
    }

    if (!m_db.beginTransaction()) {
        QMessageBox::critical(this, "Ошибка", "Не удалось начать транзакцию");
        return;
    }

    try {
        QString normalizedPhone = normalizePhone(phone);

        QString insertQuery =
            "INSERT INTO Clients (email, password_hash, first_name, last_name, phone, registration_date, is_active, role_id) "
            "VALUES (?, CONVERT(VARBINARY(64), HASHBYTES('SHA2_256', ?)), ?, ?, ?, GETDATE(), 1, 1)";

        QVector<QVariant> insertParams;
        insertParams << email << password << firstName << lastName << normalizedPhone;

        if (!m_db.executePreparedQuery(insertQuery, insertParams)) {
            throw std::runtime_error("Ошибка при регистрации пользователя");
        }

        if (!m_db.commitTransaction()) {
            throw std::runtime_error("Ошибка при коммите транзакции");
        }

        QMessageBox::information(this, "Успех",
            QString("Регистрация успешна! Добро пожаловать, %1 %2").arg(firstName).arg(lastName));

        emit loginSuccess(email);
        this->close();

    }
    catch (const std::exception& e) {
        m_db.rollbackTransaction();
        QMessageBox::critical(this, "Ошибка", QString("Ошибка регистрации: %1").arg(e.what()));
    }
}

void LoginWindow::onShowRegisterForm()
{
    ui->stackedWidget->setCurrentIndex(1);
    ui->registerEmailEdit->clear();
    ui->registerPasswordEdit->clear();
    ui->registerConfirmPasswordEdit->clear();
    ui->registerFirstNameEdit->clear();
    ui->registerLastNameEdit->clear();
    ui->registerPhoneEdit->clear();
}

void LoginWindow::onShowLoginForm()
{
    ui->stackedWidget->setCurrentIndex(0);
    ui->loginEmailEdit->clear();
    ui->loginPasswordEdit->clear();
}