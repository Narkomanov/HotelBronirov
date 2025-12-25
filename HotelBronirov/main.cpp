#include "mainwindow.h"
#include "loginwindow.h"
#include <QApplication>
#include <QMessageBox>

int main(int argc, char* argv[])
{
    QApplication a(argc, argv);
    Database& db = Database::instance();
    if (!db.connectToDatabase()) {
        QMessageBox::critical(nullptr, "Ошибка",
            "Не удалось подключиться к базе данных.\n");
        return 1;
    }
    LoginWindow loginWindow;
    MainWindow mainWindow;
    QObject::connect(&loginWindow, &LoginWindow::loginSuccess,
        &mainWindow, &MainWindow::setCurrentUserEmail);
    QObject::connect(&loginWindow, &LoginWindow::loginSuccess, [&]() {
        mainWindow.show();
        loginWindow.close();
        });
    loginWindow.show();

    return a.exec();
}