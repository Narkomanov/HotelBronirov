/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.10.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QDateEdit>
#include <QtWidgets/QFormLayout>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QSpinBox>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QTabWidget>
#include <QtWidgets/QTableView>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QVBoxLayout *verticalLayout;
    QTabWidget *tabWidget;
    QWidget *searchTab;
    QHBoxLayout *horizontalLayout;
    QGroupBox *searchGroupBox;
    QFormLayout *formLayout;
    QLabel *label;
    QDateEdit *checkInDateEdit;
    QLabel *label_2;
    QDateEdit *checkOutDateEdit;
    QLabel *label_3;
    QSpinBox *guestsSpinBox;
    QLabel *label_4;
    QSpinBox *maxPriceSpinBox;
    QHBoxLayout *horizontalLayout_4;
    QPushButton *searchRoomsButton;
    QSpacerItem *horizontalSpacer_4;
    QGroupBox *roomsGroupBox;
    QVBoxLayout *verticalLayout_2;
    QTableView *roomsTableView;
    QWidget *bookingTab;
    QGridLayout *gridLayout;
    QLabel *selectedRoomLabel;
    QGroupBox *clientGroupBox;
    QFormLayout *formLayout_2;
    QLabel *label_5;
    QLineEdit *clientEmailEdit;
    QLabel *label_6;
    QLineEdit *firstNameEdit;
    QLabel *label_7;
    QLineEdit *lastNameEdit;
    QLabel *label_8;
    QLineEdit *phoneEdit;
    QVBoxLayout *verticalLayout_3;
    QGroupBox *amenitiesGroupBox;
    QVBoxLayout *verticalLayout_6;
    QTextEdit *amenitiesTextEdit;
    QPushButton *bookRoomButton;
    QWidget *bookingsTab;
    QVBoxLayout *verticalLayout_4;
    QGroupBox *searchBookingsGroupBox;
    QHBoxLayout *horizontalLayout_2;
    QLabel *label_10;
    QLineEdit *bookingEmailEdit;
    QPushButton *viewBookingsButton;
    QSpacerItem *horizontalSpacer;
    QPushButton *cancelBookingButton;
    QTableView *bookingsTableView;
    QWidget *hotelsTab;
    QVBoxLayout *verticalLayout_5;
    QGroupBox *filterGroupBox;
    QHBoxLayout *horizontalLayout_3;
    QLabel *label_11;
    QComboBox *cityComboBox;
    QSpacerItem *horizontalSpacer_2;
    QLabel *label_12;
    QComboBox *starsComboBox;
    QSpacerItem *horizontalSpacer_3;
    QPushButton *searchHotelsButton;
    QTableView *hotelsTableView;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(1100, 650);
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        verticalLayout = new QVBoxLayout(centralwidget);
        verticalLayout->setObjectName("verticalLayout");
        tabWidget = new QTabWidget(centralwidget);
        tabWidget->setObjectName("tabWidget");
        tabWidget->setStyleSheet(QString::fromUtf8("color: black;"));
        searchTab = new QWidget();
        searchTab->setObjectName("searchTab");
        horizontalLayout = new QHBoxLayout(searchTab);
        horizontalLayout->setObjectName("horizontalLayout");
        searchGroupBox = new QGroupBox(searchTab);
        searchGroupBox->setObjectName("searchGroupBox");
        searchGroupBox->setStyleSheet(QString::fromUtf8("color: black;"));
        formLayout = new QFormLayout(searchGroupBox);
        formLayout->setObjectName("formLayout");
        label = new QLabel(searchGroupBox);
        label->setObjectName("label");
        label->setStyleSheet(QString::fromUtf8("color: black;"));

        formLayout->setWidget(0, QFormLayout::ItemRole::LabelRole, label);

        checkInDateEdit = new QDateEdit(searchGroupBox);
        checkInDateEdit->setObjectName("checkInDateEdit");
        checkInDateEdit->setStyleSheet(QString::fromUtf8("color: black;"));

        formLayout->setWidget(0, QFormLayout::ItemRole::FieldRole, checkInDateEdit);

        label_2 = new QLabel(searchGroupBox);
        label_2->setObjectName("label_2");
        label_2->setStyleSheet(QString::fromUtf8("color: black;"));

        formLayout->setWidget(1, QFormLayout::ItemRole::LabelRole, label_2);

        checkOutDateEdit = new QDateEdit(searchGroupBox);
        checkOutDateEdit->setObjectName("checkOutDateEdit");
        checkOutDateEdit->setStyleSheet(QString::fromUtf8("color: black;"));

        formLayout->setWidget(1, QFormLayout::ItemRole::FieldRole, checkOutDateEdit);

        label_3 = new QLabel(searchGroupBox);
        label_3->setObjectName("label_3");
        label_3->setStyleSheet(QString::fromUtf8("color: black;"));

        formLayout->setWidget(2, QFormLayout::ItemRole::LabelRole, label_3);

        guestsSpinBox = new QSpinBox(searchGroupBox);
        guestsSpinBox->setObjectName("guestsSpinBox");
        guestsSpinBox->setMinimum(1);
        guestsSpinBox->setMaximum(6);
        guestsSpinBox->setValue(2);
        guestsSpinBox->setStyleSheet(QString::fromUtf8("color: black;"));

        formLayout->setWidget(2, QFormLayout::ItemRole::FieldRole, guestsSpinBox);

        label_4 = new QLabel(searchGroupBox);
        label_4->setObjectName("label_4");
        label_4->setStyleSheet(QString::fromUtf8("color: black;"));

        formLayout->setWidget(3, QFormLayout::ItemRole::LabelRole, label_4);

        maxPriceSpinBox = new QSpinBox(searchGroupBox);
        maxPriceSpinBox->setObjectName("maxPriceSpinBox");
        maxPriceSpinBox->setMaximum(50000);
        maxPriceSpinBox->setValue(10000);
        maxPriceSpinBox->setStyleSheet(QString::fromUtf8("color: black;"));

        formLayout->setWidget(3, QFormLayout::ItemRole::FieldRole, maxPriceSpinBox);

        horizontalLayout_4 = new QHBoxLayout();
        horizontalLayout_4->setObjectName("horizontalLayout_4");
        searchRoomsButton = new QPushButton(searchGroupBox);
        searchRoomsButton->setObjectName("searchRoomsButton");

        horizontalLayout_4->addWidget(searchRoomsButton);

        horizontalSpacer_4 = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        horizontalLayout_4->addItem(horizontalSpacer_4);


        formLayout->setLayout(4, QFormLayout::ItemRole::SpanningRole, horizontalLayout_4);


        horizontalLayout->addWidget(searchGroupBox);

        roomsGroupBox = new QGroupBox(searchTab);
        roomsGroupBox->setObjectName("roomsGroupBox");
        roomsGroupBox->setStyleSheet(QString::fromUtf8("color: black;"));
        verticalLayout_2 = new QVBoxLayout(roomsGroupBox);
        verticalLayout_2->setObjectName("verticalLayout_2");
        roomsTableView = new QTableView(roomsGroupBox);
        roomsTableView->setObjectName("roomsTableView");
        roomsTableView->setSelectionMode(QAbstractItemView::SingleSelection);
        roomsTableView->setSelectionBehavior(QAbstractItemView::SelectRows);
        roomsTableView->setStyleSheet(QString::fromUtf8("color: black;"));

        verticalLayout_2->addWidget(roomsTableView);


        horizontalLayout->addWidget(roomsGroupBox);

        tabWidget->addTab(searchTab, QString());
        bookingTab = new QWidget();
        bookingTab->setObjectName("bookingTab");
        gridLayout = new QGridLayout(bookingTab);
        gridLayout->setObjectName("gridLayout");
        selectedRoomLabel = new QLabel(bookingTab);
        selectedRoomLabel->setObjectName("selectedRoomLabel");
        selectedRoomLabel->setAlignment(Qt::AlignCenter);
        selectedRoomLabel->setStyleSheet(QString::fromUtf8("\n"
"												color: black;\n"
"												padding: 8px;\n"
"												border: 1px solid #4a86e8;\n"
"												border-radius: 4px;\n"
"												background-color: #e8f4fd;\n"
"											"));

        gridLayout->addWidget(selectedRoomLabel, 0, 0, 1, 2);

        clientGroupBox = new QGroupBox(bookingTab);
        clientGroupBox->setObjectName("clientGroupBox");
        clientGroupBox->setStyleSheet(QString::fromUtf8("color: black;"));
        formLayout_2 = new QFormLayout(clientGroupBox);
        formLayout_2->setObjectName("formLayout_2");
        label_5 = new QLabel(clientGroupBox);
        label_5->setObjectName("label_5");
        label_5->setStyleSheet(QString::fromUtf8("color: black;"));

        formLayout_2->setWidget(0, QFormLayout::ItemRole::LabelRole, label_5);

        clientEmailEdit = new QLineEdit(clientGroupBox);
        clientEmailEdit->setObjectName("clientEmailEdit");
        clientEmailEdit->setStyleSheet(QString::fromUtf8("color: black;"));

        formLayout_2->setWidget(0, QFormLayout::ItemRole::FieldRole, clientEmailEdit);

        label_6 = new QLabel(clientGroupBox);
        label_6->setObjectName("label_6");
        label_6->setStyleSheet(QString::fromUtf8("color: black;"));

        formLayout_2->setWidget(1, QFormLayout::ItemRole::LabelRole, label_6);

        firstNameEdit = new QLineEdit(clientGroupBox);
        firstNameEdit->setObjectName("firstNameEdit");
        firstNameEdit->setStyleSheet(QString::fromUtf8("color: black;"));

        formLayout_2->setWidget(1, QFormLayout::ItemRole::FieldRole, firstNameEdit);

        label_7 = new QLabel(clientGroupBox);
        label_7->setObjectName("label_7");
        label_7->setStyleSheet(QString::fromUtf8("color: black;"));

        formLayout_2->setWidget(2, QFormLayout::ItemRole::LabelRole, label_7);

        lastNameEdit = new QLineEdit(clientGroupBox);
        lastNameEdit->setObjectName("lastNameEdit");
        lastNameEdit->setStyleSheet(QString::fromUtf8("color: black;"));

        formLayout_2->setWidget(2, QFormLayout::ItemRole::FieldRole, lastNameEdit);

        label_8 = new QLabel(clientGroupBox);
        label_8->setObjectName("label_8");
        label_8->setStyleSheet(QString::fromUtf8("color: black;"));

        formLayout_2->setWidget(3, QFormLayout::ItemRole::LabelRole, label_8);

        phoneEdit = new QLineEdit(clientGroupBox);
        phoneEdit->setObjectName("phoneEdit");
        phoneEdit->setStyleSheet(QString::fromUtf8("color: black;"));

        formLayout_2->setWidget(3, QFormLayout::ItemRole::FieldRole, phoneEdit);


        gridLayout->addWidget(clientGroupBox, 1, 0, 1, 1);

        verticalLayout_3 = new QVBoxLayout();
        verticalLayout_3->setObjectName("verticalLayout_3");
        amenitiesGroupBox = new QGroupBox(bookingTab);
        amenitiesGroupBox->setObjectName("amenitiesGroupBox");
        amenitiesGroupBox->setStyleSheet(QString::fromUtf8("color: black;"));
        verticalLayout_6 = new QVBoxLayout(amenitiesGroupBox);
        verticalLayout_6->setObjectName("verticalLayout_6");
        amenitiesTextEdit = new QTextEdit(amenitiesGroupBox);
        amenitiesTextEdit->setObjectName("amenitiesTextEdit");
        amenitiesTextEdit->setReadOnly(true);
        amenitiesTextEdit->setMaximumHeight(150);
        amenitiesTextEdit->setStyleSheet(QString::fromUtf8("color: black;"));

        verticalLayout_6->addWidget(amenitiesTextEdit);


        verticalLayout_3->addWidget(amenitiesGroupBox);

        bookRoomButton = new QPushButton(bookingTab);
        bookRoomButton->setObjectName("bookRoomButton");
        bookRoomButton->setMinimumHeight(40);

        verticalLayout_3->addWidget(bookRoomButton);


        gridLayout->addLayout(verticalLayout_3, 1, 1, 1, 1);

        tabWidget->addTab(bookingTab, QString());
        bookingsTab = new QWidget();
        bookingsTab->setObjectName("bookingsTab");
        verticalLayout_4 = new QVBoxLayout(bookingsTab);
        verticalLayout_4->setObjectName("verticalLayout_4");
        searchBookingsGroupBox = new QGroupBox(bookingsTab);
        searchBookingsGroupBox->setObjectName("searchBookingsGroupBox");
        searchBookingsGroupBox->setStyleSheet(QString::fromUtf8("color: black;"));
        horizontalLayout_2 = new QHBoxLayout(searchBookingsGroupBox);
        horizontalLayout_2->setObjectName("horizontalLayout_2");
        label_10 = new QLabel(searchBookingsGroupBox);
        label_10->setObjectName("label_10");
        label_10->setStyleSheet(QString::fromUtf8("color: black;"));

        horizontalLayout_2->addWidget(label_10);

        bookingEmailEdit = new QLineEdit(searchBookingsGroupBox);
        bookingEmailEdit->setObjectName("bookingEmailEdit");
        bookingEmailEdit->setStyleSheet(QString::fromUtf8("color: black;"));

        horizontalLayout_2->addWidget(bookingEmailEdit);

        viewBookingsButton = new QPushButton(searchBookingsGroupBox);
        viewBookingsButton->setObjectName("viewBookingsButton");

        horizontalLayout_2->addWidget(viewBookingsButton);

        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        horizontalLayout_2->addItem(horizontalSpacer);

        cancelBookingButton = new QPushButton(searchBookingsGroupBox);
        cancelBookingButton->setObjectName("cancelBookingButton");

        horizontalLayout_2->addWidget(cancelBookingButton);


        verticalLayout_4->addWidget(searchBookingsGroupBox);

        bookingsTableView = new QTableView(bookingsTab);
        bookingsTableView->setObjectName("bookingsTableView");
        bookingsTableView->setStyleSheet(QString::fromUtf8("color: black;"));

        verticalLayout_4->addWidget(bookingsTableView);

        tabWidget->addTab(bookingsTab, QString());
        hotelsTab = new QWidget();
        hotelsTab->setObjectName("hotelsTab");
        verticalLayout_5 = new QVBoxLayout(hotelsTab);
        verticalLayout_5->setObjectName("verticalLayout_5");
        filterGroupBox = new QGroupBox(hotelsTab);
        filterGroupBox->setObjectName("filterGroupBox");
        filterGroupBox->setStyleSheet(QString::fromUtf8("color: black;"));
        horizontalLayout_3 = new QHBoxLayout(filterGroupBox);
        horizontalLayout_3->setObjectName("horizontalLayout_3");
        label_11 = new QLabel(filterGroupBox);
        label_11->setObjectName("label_11");
        label_11->setStyleSheet(QString::fromUtf8("color: black;"));

        horizontalLayout_3->addWidget(label_11);

        cityComboBox = new QComboBox(filterGroupBox);
        cityComboBox->setObjectName("cityComboBox");
        cityComboBox->setStyleSheet(QString::fromUtf8("\n"
"															QComboBox { color: black; }\n"
"															QComboBox QAbstractItemView { color: black; }\n"
"														"));

        horizontalLayout_3->addWidget(cityComboBox);

        horizontalSpacer_2 = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        horizontalLayout_3->addItem(horizontalSpacer_2);

        label_12 = new QLabel(filterGroupBox);
        label_12->setObjectName("label_12");
        label_12->setStyleSheet(QString::fromUtf8("color: black;"));

        horizontalLayout_3->addWidget(label_12);

        starsComboBox = new QComboBox(filterGroupBox);
        starsComboBox->setObjectName("starsComboBox");
        starsComboBox->setStyleSheet(QString::fromUtf8("\n"
"															QComboBox { color: black; }\n"
"															QComboBox QAbstractItemView { color: black; }\n"
"														"));

        horizontalLayout_3->addWidget(starsComboBox);

        horizontalSpacer_3 = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        horizontalLayout_3->addItem(horizontalSpacer_3);

        searchHotelsButton = new QPushButton(filterGroupBox);
        searchHotelsButton->setObjectName("searchHotelsButton");

        horizontalLayout_3->addWidget(searchHotelsButton);


        verticalLayout_5->addWidget(filterGroupBox);

        hotelsTableView = new QTableView(hotelsTab);
        hotelsTableView->setObjectName("hotelsTableView");
        hotelsTableView->setStyleSheet(QString::fromUtf8("color: black;"));

        verticalLayout_5->addWidget(hotelsTableView);

        tabWidget->addTab(hotelsTab, QString());

        verticalLayout->addWidget(tabWidget);

        MainWindow->setCentralWidget(centralwidget);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName("statusbar");
        statusbar->setStyleSheet(QString::fromUtf8("color: black;"));
        MainWindow->setStatusBar(statusbar);

        retranslateUi(MainWindow);

        tabWidget->setCurrentIndex(0);


        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "\320\221\321\200\320\276\320\275\320\270\321\200\320\276\320\262\320\260\320\275\320\270\320\265 \320\276\321\202\320\265\320\273\320\265\320\271", nullptr));
        searchGroupBox->setTitle(QCoreApplication::translate("MainWindow", "\320\237\320\260\321\200\320\260\320\274\320\265\321\202\321\200\321\213 \320\277\320\276\320\270\321\201\320\272\320\260", nullptr));
        label->setText(QCoreApplication::translate("MainWindow", "\320\224\320\260\321\202\320\260 \320\267\320\260\320\265\320\267\320\264\320\260:", nullptr));
        label_2->setText(QCoreApplication::translate("MainWindow", "\320\224\320\260\321\202\320\260 \320\262\321\213\320\265\320\267\320\264\320\260:", nullptr));
        label_3->setText(QCoreApplication::translate("MainWindow", "\320\232\320\276\320\273\320\270\321\207\320\265\321\201\321\202\320\262\320\276 \320\263\320\276\321\201\321\202\320\265\320\271:", nullptr));
        label_4->setText(QCoreApplication::translate("MainWindow", "\320\234\320\260\320\272\321\201. \321\206\320\265\320\275\320\260:", nullptr));
        maxPriceSpinBox->setSuffix(QCoreApplication::translate("MainWindow", " \321\200\321\203\320\261.", nullptr));
        searchRoomsButton->setText(QCoreApplication::translate("MainWindow", "\320\235\320\260\320\271\321\202\320\270 \320\275\320\276\320\274\320\265\321\200\320\260", nullptr));
        roomsGroupBox->setTitle(QCoreApplication::translate("MainWindow", "\320\224\320\276\321\201\321\202\321\203\320\277\320\275\321\213\320\265 \320\275\320\276\320\274\320\265\321\200\320\260", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(searchTab), QCoreApplication::translate("MainWindow", "\320\237\320\276\320\270\321\201\320\272 \320\275\320\276\320\274\320\265\321\200\320\276\320\262", nullptr));
        selectedRoomLabel->setText(QCoreApplication::translate("MainWindow", "\320\222\321\213\320\261\320\265\321\200\320\270\321\202\320\265 \320\275\320\276\320\274\320\265\321\200 \320\275\320\260 \320\262\320\272\320\273\320\260\320\264\320\272\320\265 \"\320\237\320\276\320\270\321\201\320\272\"", nullptr));
        clientGroupBox->setTitle(QCoreApplication::translate("MainWindow", "\320\224\320\260\320\275\320\275\321\213\320\265 \320\272\320\273\320\270\320\265\320\275\321\202\320\260", nullptr));
        label_5->setText(QCoreApplication::translate("MainWindow", "Email:", nullptr));
        clientEmailEdit->setPlaceholderText(QCoreApplication::translate("MainWindow", "example@mail.com", nullptr));
        label_6->setText(QCoreApplication::translate("MainWindow", "\320\230\320\274\321\217:", nullptr));
        label_7->setText(QCoreApplication::translate("MainWindow", "\320\244\320\260\320\274\320\270\320\273\320\270\321\217:", nullptr));
        label_8->setText(QCoreApplication::translate("MainWindow", "\320\242\320\265\320\273\320\265\321\204\320\276\320\275:", nullptr));
        phoneEdit->setPlaceholderText(QCoreApplication::translate("MainWindow", "+7 (XXX) XXX-XX-XX", nullptr));
        amenitiesGroupBox->setTitle(QCoreApplication::translate("MainWindow", "\320\243\320\264\320\276\320\261\321\201\321\202\320\262\320\260 \320\275\320\276\320\274\320\265\321\200\320\260", nullptr));
        bookRoomButton->setText(QCoreApplication::translate("MainWindow", "\320\227\320\260\320\261\321\200\320\276\320\275\320\270\321\200\320\276\320\262\320\260\321\202\321\214", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(bookingTab), QCoreApplication::translate("MainWindow", "\320\221\321\200\320\276\320\275\320\270\321\200\320\276\320\262\320\260\320\275\320\270\320\265", nullptr));
        searchBookingsGroupBox->setTitle(QCoreApplication::translate("MainWindow", "\320\237\320\276\320\270\321\201\320\272 \320\261\321\200\320\276\320\275\320\270\321\200\320\276\320\262\320\260\320\275\320\270\320\271", nullptr));
        label_10->setText(QCoreApplication::translate("MainWindow", "Email \320\272\320\273\320\270\320\265\320\275\321\202\320\260:", nullptr));
        bookingEmailEdit->setPlaceholderText(QCoreApplication::translate("MainWindow", "\320\222\320\262\320\265\320\264\320\270\321\202\320\265 email \320\264\320\273\321\217 \320\277\320\276\320\270\321\201\320\272\320\260", nullptr));
        viewBookingsButton->setText(QCoreApplication::translate("MainWindow", "\320\235\320\260\320\271\321\202\320\270", nullptr));
        cancelBookingButton->setText(QCoreApplication::translate("MainWindow", "\320\236\321\202\320\274\320\265\320\275\320\270\321\202\321\214 \320\262\321\213\320\261\321\200\320\260\320\275\320\275\320\276\320\265", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(bookingsTab), QCoreApplication::translate("MainWindow", "\320\234\320\276\320\270 \320\261\321\200\320\276\320\275\320\270\321\200\320\276\320\262\320\260\320\275\320\270\321\217", nullptr));
        filterGroupBox->setTitle(QCoreApplication::translate("MainWindow", "\320\244\320\270\320\273\321\214\321\202\321\200\321\213", nullptr));
        label_11->setText(QCoreApplication::translate("MainWindow", "\320\223\320\276\321\200\320\276\320\264:", nullptr));
        label_12->setText(QCoreApplication::translate("MainWindow", "\320\227\320\262\320\265\320\267\320\264\321\213:", nullptr));
        searchHotelsButton->setText(QCoreApplication::translate("MainWindow", "\320\236\320\261\320\275\320\276\320\262\320\270\321\202\321\214", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(hotelsTab), QCoreApplication::translate("MainWindow", "\320\236\321\202\320\265\320\273\320\270", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
