/********************************************************************************
** Form generated from reading UI file 'loginwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.10.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_LOGINWINDOW_H
#define UI_LOGINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QFormLayout>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QStackedWidget>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_LoginWindow
{
public:
    QWidget *centralwidget;
    QVBoxLayout *verticalLayout;
    QStackedWidget *stackedWidget;
    QWidget *loginPage;
    QVBoxLayout *verticalLayout_2;
    QSpacerItem *verticalSpacer;
    QGroupBox *loginGroupBox;
    QFormLayout *formLayout;
    QLabel *label;
    QLineEdit *loginEmailEdit;
    QLabel *label_2;
    QLineEdit *loginPasswordEdit;
    QHBoxLayout *horizontalLayout;
    QPushButton *loginButton;
    QSpacerItem *horizontalSpacer;
    QPushButton *showRegisterButton;
    QSpacerItem *verticalSpacer_2;
    QWidget *registerPage;
    QVBoxLayout *verticalLayout_3;
    QSpacerItem *verticalSpacer_3;
    QGroupBox *registerGroupBox;
    QFormLayout *formLayout_2;
    QLabel *label_3;
    QLineEdit *registerEmailEdit;
    QLabel *label_4;
    QLineEdit *registerPasswordEdit;
    QLabel *label_5;
    QLineEdit *registerConfirmPasswordEdit;
    QLabel *label_6;
    QLineEdit *registerFirstNameEdit;
    QLabel *label_7;
    QLineEdit *registerLastNameEdit;
    QLabel *label_8;
    QLineEdit *registerPhoneEdit;
    QHBoxLayout *horizontalLayout_2;
    QPushButton *registerButton;
    QSpacerItem *horizontalSpacer_2;
    QPushButton *showLoginButton;
    QSpacerItem *verticalSpacer_4;

    void setupUi(QMainWindow *LoginWindow)
    {
        if (LoginWindow->objectName().isEmpty())
            LoginWindow->setObjectName("LoginWindow");
        LoginWindow->resize(400, 500);
        centralwidget = new QWidget(LoginWindow);
        centralwidget->setObjectName("centralwidget");
        verticalLayout = new QVBoxLayout(centralwidget);
        verticalLayout->setObjectName("verticalLayout");
        stackedWidget = new QStackedWidget(centralwidget);
        stackedWidget->setObjectName("stackedWidget");
        loginPage = new QWidget();
        loginPage->setObjectName("loginPage");
        verticalLayout_2 = new QVBoxLayout(loginPage);
        verticalLayout_2->setObjectName("verticalLayout_2");
        verticalSpacer = new QSpacerItem(20, 40, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        verticalLayout_2->addItem(verticalSpacer);

        loginGroupBox = new QGroupBox(loginPage);
        loginGroupBox->setObjectName("loginGroupBox");
        formLayout = new QFormLayout(loginGroupBox);
        formLayout->setObjectName("formLayout");
        label = new QLabel(loginGroupBox);
        label->setObjectName("label");

        formLayout->setWidget(0, QFormLayout::ItemRole::LabelRole, label);

        loginEmailEdit = new QLineEdit(loginGroupBox);
        loginEmailEdit->setObjectName("loginEmailEdit");

        formLayout->setWidget(0, QFormLayout::ItemRole::FieldRole, loginEmailEdit);

        label_2 = new QLabel(loginGroupBox);
        label_2->setObjectName("label_2");

        formLayout->setWidget(1, QFormLayout::ItemRole::LabelRole, label_2);

        loginPasswordEdit = new QLineEdit(loginGroupBox);
        loginPasswordEdit->setObjectName("loginPasswordEdit");
        loginPasswordEdit->setEchoMode(QLineEdit::Password);

        formLayout->setWidget(1, QFormLayout::ItemRole::FieldRole, loginPasswordEdit);

        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName("horizontalLayout");
        loginButton = new QPushButton(loginGroupBox);
        loginButton->setObjectName("loginButton");

        horizontalLayout->addWidget(loginButton);

        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        horizontalLayout->addItem(horizontalSpacer);

        showRegisterButton = new QPushButton(loginGroupBox);
        showRegisterButton->setObjectName("showRegisterButton");

        horizontalLayout->addWidget(showRegisterButton);


        formLayout->setLayout(2, QFormLayout::ItemRole::SpanningRole, horizontalLayout);


        verticalLayout_2->addWidget(loginGroupBox);

        verticalSpacer_2 = new QSpacerItem(20, 40, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        verticalLayout_2->addItem(verticalSpacer_2);

        stackedWidget->addWidget(loginPage);
        registerPage = new QWidget();
        registerPage->setObjectName("registerPage");
        verticalLayout_3 = new QVBoxLayout(registerPage);
        verticalLayout_3->setObjectName("verticalLayout_3");
        verticalSpacer_3 = new QSpacerItem(20, 40, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        verticalLayout_3->addItem(verticalSpacer_3);

        registerGroupBox = new QGroupBox(registerPage);
        registerGroupBox->setObjectName("registerGroupBox");
        formLayout_2 = new QFormLayout(registerGroupBox);
        formLayout_2->setObjectName("formLayout_2");
        label_3 = new QLabel(registerGroupBox);
        label_3->setObjectName("label_3");

        formLayout_2->setWidget(0, QFormLayout::ItemRole::LabelRole, label_3);

        registerEmailEdit = new QLineEdit(registerGroupBox);
        registerEmailEdit->setObjectName("registerEmailEdit");

        formLayout_2->setWidget(0, QFormLayout::ItemRole::FieldRole, registerEmailEdit);

        label_4 = new QLabel(registerGroupBox);
        label_4->setObjectName("label_4");

        formLayout_2->setWidget(1, QFormLayout::ItemRole::LabelRole, label_4);

        registerPasswordEdit = new QLineEdit(registerGroupBox);
        registerPasswordEdit->setObjectName("registerPasswordEdit");
        registerPasswordEdit->setEchoMode(QLineEdit::Password);

        formLayout_2->setWidget(1, QFormLayout::ItemRole::FieldRole, registerPasswordEdit);

        label_5 = new QLabel(registerGroupBox);
        label_5->setObjectName("label_5");

        formLayout_2->setWidget(2, QFormLayout::ItemRole::LabelRole, label_5);

        registerConfirmPasswordEdit = new QLineEdit(registerGroupBox);
        registerConfirmPasswordEdit->setObjectName("registerConfirmPasswordEdit");
        registerConfirmPasswordEdit->setEchoMode(QLineEdit::Password);

        formLayout_2->setWidget(2, QFormLayout::ItemRole::FieldRole, registerConfirmPasswordEdit);

        label_6 = new QLabel(registerGroupBox);
        label_6->setObjectName("label_6");

        formLayout_2->setWidget(3, QFormLayout::ItemRole::LabelRole, label_6);

        registerFirstNameEdit = new QLineEdit(registerGroupBox);
        registerFirstNameEdit->setObjectName("registerFirstNameEdit");

        formLayout_2->setWidget(3, QFormLayout::ItemRole::FieldRole, registerFirstNameEdit);

        label_7 = new QLabel(registerGroupBox);
        label_7->setObjectName("label_7");

        formLayout_2->setWidget(4, QFormLayout::ItemRole::LabelRole, label_7);

        registerLastNameEdit = new QLineEdit(registerGroupBox);
        registerLastNameEdit->setObjectName("registerLastNameEdit");

        formLayout_2->setWidget(4, QFormLayout::ItemRole::FieldRole, registerLastNameEdit);

        label_8 = new QLabel(registerGroupBox);
        label_8->setObjectName("label_8");

        formLayout_2->setWidget(5, QFormLayout::ItemRole::LabelRole, label_8);

        registerPhoneEdit = new QLineEdit(registerGroupBox);
        registerPhoneEdit->setObjectName("registerPhoneEdit");

        formLayout_2->setWidget(5, QFormLayout::ItemRole::FieldRole, registerPhoneEdit);

        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setObjectName("horizontalLayout_2");
        registerButton = new QPushButton(registerGroupBox);
        registerButton->setObjectName("registerButton");

        horizontalLayout_2->addWidget(registerButton);

        horizontalSpacer_2 = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        horizontalLayout_2->addItem(horizontalSpacer_2);

        showLoginButton = new QPushButton(registerGroupBox);
        showLoginButton->setObjectName("showLoginButton");

        horizontalLayout_2->addWidget(showLoginButton);


        formLayout_2->setLayout(6, QFormLayout::ItemRole::SpanningRole, horizontalLayout_2);


        verticalLayout_3->addWidget(registerGroupBox);

        verticalSpacer_4 = new QSpacerItem(20, 40, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        verticalLayout_3->addItem(verticalSpacer_4);

        stackedWidget->addWidget(registerPage);

        verticalLayout->addWidget(stackedWidget);

        LoginWindow->setCentralWidget(centralwidget);

        retranslateUi(LoginWindow);

        stackedWidget->setCurrentIndex(0);


        QMetaObject::connectSlotsByName(LoginWindow);
    } // setupUi

    void retranslateUi(QMainWindow *LoginWindow)
    {
        LoginWindow->setWindowTitle(QCoreApplication::translate("LoginWindow", "\320\222\321\205\320\276\320\264 \320\262 \321\201\320\270\321\201\321\202\320\265\320\274\321\203", nullptr));
        loginGroupBox->setTitle(QCoreApplication::translate("LoginWindow", "\320\222\321\205\320\276\320\264 \320\262 \321\201\320\270\321\201\321\202\320\265\320\274\321\203", nullptr));
        label->setText(QCoreApplication::translate("LoginWindow", "Email:", nullptr));
        loginEmailEdit->setPlaceholderText(QCoreApplication::translate("LoginWindow", "example@mail.com", nullptr));
        label_2->setText(QCoreApplication::translate("LoginWindow", "\320\237\320\260\321\200\320\276\320\273\321\214:", nullptr));
        loginButton->setText(QCoreApplication::translate("LoginWindow", "\320\222\320\276\320\271\321\202\320\270", nullptr));
        showRegisterButton->setText(QCoreApplication::translate("LoginWindow", "\320\240\320\265\320\263\320\270\321\201\321\202\321\200\320\260\321\206\320\270\321\217", nullptr));
        registerGroupBox->setTitle(QCoreApplication::translate("LoginWindow", "\320\240\320\265\320\263\320\270\321\201\321\202\321\200\320\260\321\206\320\270\321\217", nullptr));
        label_3->setText(QCoreApplication::translate("LoginWindow", "Email:", nullptr));
        registerEmailEdit->setPlaceholderText(QCoreApplication::translate("LoginWindow", "example@mail.com", nullptr));
        label_4->setText(QCoreApplication::translate("LoginWindow", "\320\237\320\260\321\200\320\276\320\273\321\214:", nullptr));
        label_5->setText(QCoreApplication::translate("LoginWindow", "\320\237\320\276\320\264\321\202\320\262\320\265\321\200\320\266\320\264\320\265\320\275\320\270\320\265:", nullptr));
        label_6->setText(QCoreApplication::translate("LoginWindow", "\320\230\320\274\321\217:", nullptr));
        label_7->setText(QCoreApplication::translate("LoginWindow", "\320\244\320\260\320\274\320\270\320\273\320\270\321\217:", nullptr));
        label_8->setText(QCoreApplication::translate("LoginWindow", "\320\242\320\265\320\273\320\265\321\204\320\276\320\275:", nullptr));
        registerPhoneEdit->setPlaceholderText(QCoreApplication::translate("LoginWindow", "+7 (XXX) XXX-XX-XX", nullptr));
        registerButton->setText(QCoreApplication::translate("LoginWindow", "\320\227\320\260\321\200\320\265\320\263\320\270\321\201\321\202\321\200\320\270\321\200\320\276\320\262\320\260\321\202\321\214\321\201\321\217", nullptr));
        showLoginButton->setText(QCoreApplication::translate("LoginWindow", "\320\235\320\260\320\267\320\260\320\264", nullptr));
    } // retranslateUi

};

namespace Ui {
    class LoginWindow: public Ui_LoginWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_LOGINWINDOW_H
