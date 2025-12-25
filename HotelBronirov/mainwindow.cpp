#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QMessageBox>
#include <QSqlQuery>
#include <QSqlError>
#include <QDate>
#include <QStatusBar>
#include <QColor>
#include <QRegularExpression>
#include <QRegularExpressionValidator>
#include <QHeaderView>

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , m_db(Database::instance())
    , m_selectedRoomId(-1)
    , m_lastCacheUpdate(QDateTime::currentDateTime())
    , m_hotelModel(nullptr)
    , m_roomModel(nullptr)
    , m_bookingModel(nullptr)
{
    ui->setupUi(this);
    setStyleSheet(R"(
        /* Основное окно */
        QMainWindow {
            background-color: #f5f5f5;
        }
        
        /* Группы */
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
        
        /* Кнопки */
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
        QPushButton:disabled {
            background-color: #cccccc;
            color: #666666;
        }
        
        /* Поля ввода */
        QLineEdit, QDateEdit, QSpinBox, QComboBox {
            padding: 5px;
            border: 1px solid #ccc;
            border-radius: 3px;
            background-color: white;
            color: black;
            selection-background-color: #4a86e8;
            selection-color: white;
        }
        
        /* Метки */
        QLabel {
            color: black;
        }
        
        /* Таблицы */
        QTableView {
            background-color: white;
            alternate-background-color: #f9f9f9;
            gridline-color: #eee;
            border: 1px solid #ccc;
            color: black;
        }
        QTableView::item {
            color: black;
        }
        QTableView::item:selected {
            background-color: #4a86e8;
            color: white;
        }
        
        /* Заголовки таблиц */
        QHeaderView::section {
            background-color: #e9e9e9;
            padding: 5px;
            border: 1px solid #ddd;
            font-weight: bold;
            color: black;
        }
        
        /* Вкладки */
        QTabWidget::pane {
            border: 1px solid #ccc;
            background-color: white;
            color: black;
        }
        QTabBar::tab {
            background-color: #e9e9e9;
            padding: 8px 16px;
            margin-right: 2px;
            border: 1px solid #ccc;
            border-bottom: none;
            border-top-left-radius: 3px;
            border-top-right-radius: 3px;
            color: black;
        }
        QTabBar::tab:selected {
            background-color: white;
            border-bottom-color: white;
            color: black;
        }
        
        /* Статус-бар */
        QStatusBar {
            color: black;
            background-color: #e9e9e9;
        }
        
        /* Выпадающие списки */
        QComboBox QAbstractItemView {
            background-color: white;
            color: black;
            selection-background-color: #4a86e8;
            selection-color: white;
        }
        
        /* Текстовое поле */
        QTextEdit {
            background-color: white;
            color: black;
            border: 1px solid #ccc;
            border-radius: 3px;
        }
    )");

    m_hotelModel = new QStandardItemModel(this);
    m_roomModel = new QStandardItemModel(this);
    m_bookingModel = new QStandardItemModel(this);

    ui->hotelsTableView->setModel(m_hotelModel);
    ui->hotelsTableView->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->hotelsTableView->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->hotelsTableView->horizontalHeader()->setStretchLastSection(true);
    ui->hotelsTableView->setAlternatingRowColors(true);

    ui->roomsTableView->setModel(m_roomModel);
    ui->roomsTableView->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->roomsTableView->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->roomsTableView->horizontalHeader()->setStretchLastSection(true);
    ui->roomsTableView->setAlternatingRowColors(true);

    ui->bookingsTableView->setModel(m_bookingModel);
    ui->bookingsTableView->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->bookingsTableView->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->bookingsTableView->horizontalHeader()->setStretchLastSection(true);
    ui->bookingsTableView->setAlternatingRowColors(true);

    QStringList hotelHeaders = { "Название", "Город", "Страна", "Звезды", "Телефон", "Email" };
    m_hotelModel->setHorizontalHeaderLabels(hotelHeaders);

    QStringList roomHeaders = { "Номер", "Тип", "Цена/ночь", "Отель", "Город", "Вместимость", "Этаж" };
    m_roomModel->setHorizontalHeaderLabels(roomHeaders);

    QStringList bookingHeaders = { "ID", "Отель", "Номер", "Заезд", "Выезд", "Статус", "Стоимость" };
    m_bookingModel->setHorizontalHeaderLabels(bookingHeaders);

    ui->checkInDateEdit->setDate(QDate::currentDate());
    ui->checkOutDateEdit->setDate(QDate::currentDate().addDays(3));

    ui->starsComboBox->clear();
    ui->starsComboBox->addItem("Все");
    ui->starsComboBox->addItem("5 звезд");
    ui->starsComboBox->addItem("4 звезды");
    ui->starsComboBox->addItem("3 звезды");
    ui->starsComboBox->addItem("2 звезды");
    ui->starsComboBox->addItem("1 звезда");

    ui->clientEmailEdit->setVisible(false);
    ui->label_5->setVisible(false);

    ui->bookingEmailEdit->setVisible(false);
    ui->label_10->setVisible(false);
    ui->viewBookingsButton->setText("Мои бронирования");

    connect(ui->searchRoomsButton, &QPushButton::clicked,
        this, &MainWindow::onSearchRooms);
    connect(ui->bookRoomButton, &QPushButton::clicked,
        this, &MainWindow::onBookRoom);
    connect(ui->viewBookingsButton, &QPushButton::clicked,
        this, &MainWindow::loadCurrentUserBookings);
    connect(ui->cancelBookingButton, &QPushButton::clicked,
        this, &MainWindow::onCancelBooking);
    connect(ui->searchHotelsButton, &QPushButton::clicked,
        this, &MainWindow::onFilterChanged);

    connect(ui->cityComboBox, &QComboBox::currentTextChanged,
        this, &MainWindow::onFilterChanged);
    connect(ui->starsComboBox, &QComboBox::currentTextChanged,
        this, &MainWindow::onFilterChanged);

    connect(ui->checkInDateEdit, &QDateEdit::dateChanged,
        this, &MainWindow::onDateChanged);
    connect(ui->checkOutDateEdit, &QDateEdit::dateChanged,
        this, &MainWindow::onDateChanged);

    connect(ui->roomsTableView, &QTableView::clicked,
        this, &MainWindow::onRoomSelected);

    if (!m_db.connectToDatabase()) {
        QMessageBox::critical(this, "Ошибка",
            "Не удалось подключиться к базе данных");
    }
    else {
        loadHotels();
        onFilterChanged();
        onSearchRooms();
    }

    statusBar()->showMessage("Готово к работе", 3000);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::setCurrentUserEmail(const QString& email)
{
    m_currentUserEmail = email;
    if (!email.isEmpty()) {
        QString query = "SELECT first_name, last_name, phone FROM Clients WHERE email = ?";
        QVector<QVariant> params;
        params << email;

        QSqlQuery result = m_db.executePreparedSelect(query, params);
        if (result.next()) {
            QString firstName = result.value("first_name").toString();
            QString lastName = result.value("last_name").toString();
            QString phone = result.value("phone").toString();

            ui->firstNameEdit->setText(firstName);
            ui->lastNameEdit->setText(lastName);
            ui->phoneEdit->setText(phone);

            ui->firstNameEdit->setEnabled(false);
            ui->lastNameEdit->setEnabled(false);
            ui->phoneEdit->setEnabled(false);

            loadCurrentUserBookings();

            statusBar()->showMessage(QString("Вы вошли как: %1 %2").arg(firstName).arg(lastName), 5000);
        }
    }
}

QString MainWindow::getCurrentUserEmail() const
{
    return m_currentUserEmail;
}

void MainWindow::loadCurrentUserBookings()
{
    if (m_currentUserEmail.isEmpty()) {
        QMessageBox::warning(this, "Ошибка", "Пожалуйста, войдите в систему");
        return;
    }

    QString query =
        "SELECT b.id, h.name as hotel_name, r.room_number, "
        "b.check_in_date, b.check_out_date, b.status, b.total_price, b.guests_count "
        "FROM Bookings b "
        "JOIN Clients c ON b.client_id = c.id "
        "JOIN Rooms r ON b.room_id = r.id "
        "JOIN Hotels h ON r.hotel_id = h.id "
        "WHERE c.email = ? "
        "ORDER BY b.check_in_date DESC";

    QVector<QVariant> params;
    params << m_currentUserEmail;

    QSqlQuery result = m_db.executePreparedSelect(query, params);

    m_bookingModel->removeRows(0, m_bookingModel->rowCount());

    int row = 0;
    while (result.next()) {
        m_bookingModel->insertRow(row);

        QStandardItem* idItem = new QStandardItem(result.value("id").toString());
        idItem->setForeground(Qt::black);
        idItem->setTextAlignment(Qt::AlignCenter | Qt::AlignVCenter);
        m_bookingModel->setItem(row, 0, idItem);

        QStandardItem* hotelItem = new QStandardItem(result.value("hotel_name").toString());
        hotelItem->setForeground(Qt::black);
        m_bookingModel->setItem(row, 1, hotelItem);

        QStandardItem* roomItem = new QStandardItem(result.value("room_number").toString());
        roomItem->setForeground(Qt::black);
        m_bookingModel->setItem(row, 2, roomItem);

        QStandardItem* checkInItem = new QStandardItem(
            result.value("check_in_date").toDate().toString("dd.MM.yyyy"));
        checkInItem->setForeground(Qt::black);
        m_bookingModel->setItem(row, 3, checkInItem);

        QStandardItem* checkOutItem = new QStandardItem(
            result.value("check_out_date").toDate().toString("dd.MM.yyyy"));
        checkOutItem->setForeground(Qt::black);
        m_bookingModel->setItem(row, 4, checkOutItem);

        QStandardItem* statusItem = new QStandardItem(result.value("status").toString());
        QString status = result.value("status").toString();
        statusItem->setForeground(Qt::black);

        if (status == "confirmed") {
            statusItem->setBackground(QColor(220, 255, 220));
        }
        else if (status == "cancelled") {
            statusItem->setBackground(QColor(255, 220, 220));
        }
        else if (status == "pending") {
            statusItem->setBackground(QColor(255, 255, 200));
        }
        else if (status == "completed") {
            statusItem->setBackground(QColor(220, 240, 255));
        }

        m_bookingModel->setItem(row, 5, statusItem);

        QStandardItem* priceItem = new QStandardItem(
            QString::number(result.value("total_price").toDouble(), 'f', 2) + " руб.");
        priceItem->setForeground(Qt::black);
        priceItem->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);
        m_bookingModel->setItem(row, 6, priceItem);

        row++;
    }

    ui->bookingsTableView->resizeColumnsToContents();
    statusBar()->showMessage(QString("Найдено бронирований: %1").arg(row), 2000);
}

void MainWindow::onRoomSelected(const QModelIndex& index)
{
    if (!index.isValid()) {
        return;
    }

    int row = index.row();
    if (row < 0 || row >= m_roomModel->rowCount()) {
        return;
    }

    m_selectedRoomId = m_roomModel->item(row, 0)->data(Qt::UserRole).toInt();
    QString roomNumber = m_roomModel->item(row, 0)->text();
    QString roomType = m_roomModel->item(row, 1)->text();
    QString price = m_roomModel->item(row, 2)->text();
    QString hotel = m_roomModel->item(row, 3)->text();
    QString capacity = m_roomModel->item(row, 5)->text();

    QString roomInfo = QString("Выбран номер: %1 | Тип: %2 | Цена: %3 руб./ночь | Отель: %4 | Вместимость: %5 чел.")
        .arg(roomNumber)
        .arg(roomType)
        .arg(price)
        .arg(hotel)
        .arg(capacity);

    ui->selectedRoomLabel->setText(roomInfo);
    ui->selectedRoomLabel->setStyleSheet("QLabel { padding: 8px; border: 1px solid #4a86e8; border-radius: 4px; background-color: #e8f4fd; }");

    updateRoomDetails(m_selectedRoomId);
    ui->tabWidget->setCurrentIndex(1);

    statusBar()->showMessage(roomInfo, 3000);
}

void MainWindow::loadHotels()
{
    if (!m_cachedCities.isEmpty() &&
        m_lastCacheUpdate.secsTo(QDateTime::currentDateTime()) < 300) {
        ui->cityComboBox->clear();
        ui->cityComboBox->addItem("Все города");
        for (const QString& city : m_cachedCities) {
            ui->cityComboBox->addItem(city);
        }
        return;
    }

    QString query =
        "SELECT DISTINCT city, country FROM Hotels "
        "ORDER BY country, city";

    QSqlQuery result = m_db.executeSelect(query);

    ui->cityComboBox->clear();
    ui->cityComboBox->addItem("Все города");

    m_cachedCities.clear();

    while (result.next()) {
        QString city = result.value("city").toString();
        QString country = result.value("country").toString();
        QString displayText = city + ", " + country;

        ui->cityComboBox->addItem(displayText);
        m_cachedCities.append(displayText);
    }

    m_lastCacheUpdate = QDateTime::currentDateTime();
}

void MainWindow::onSearchRooms()
{
    if (!validateDates(ui->checkInDateEdit->date(), ui->checkOutDateEdit->date())) {
        return;
    }

    QDate checkIn = ui->checkInDateEdit->date();
    QDate checkOut = ui->checkOutDateEdit->date();

    m_roomModel->removeRows(0, m_roomModel->rowCount());

    QString query = QString(
        "SELECT r.id, r.room_number, rt.name as room_type, "
        "r.price_per_night, h.name as hotel_name, h.city, "
        "rt.capacity, r.floor, r.is_available "
        "FROM Rooms r "
        "JOIN RoomTypes rt ON r.room_type_id = rt.id "
        "JOIN Hotels h ON r.hotel_id = h.id "
        "WHERE rt.capacity >= %1 "
        "AND r.price_per_night <= %2 ")
        .arg(ui->guestsSpinBox->value())
        .arg(ui->maxPriceSpinBox->value());

    query += QString(
        "AND r.id NOT IN ("
        "    SELECT room_id FROM Bookings "
        "    WHERE status IN ('pending', 'confirmed', 'checked_in') "
        "    AND NOT (check_out_date <= '%1' OR check_in_date >= '%2')"
        ") "
        "ORDER BY r.price_per_night, r.is_available DESC")
        .arg(checkIn.toString("yyyy-MM-dd"))
        .arg(checkOut.toString("yyyy-MM-dd"));

    QSqlQuery result = m_db.executeSelect(query);

    int row = 0;
    while (result.next()) {
        m_roomModel->insertRow(row);

        QStandardItem* roomNumberItem = new QStandardItem(result.value("room_number").toString());
        roomNumberItem->setData(result.value("id").toInt(), Qt::UserRole);
        roomNumberItem->setForeground(Qt::black);

        bool isAvailable = result.value("is_available").toBool();
        if (!isAvailable) {
            roomNumberItem->setText(roomNumberItem->text() + " (на ремонте)");
            roomNumberItem->setForeground(Qt::red);
        }

        m_roomModel->setItem(row, 0, roomNumberItem);

        QStandardItem* roomTypeItem = new QStandardItem(result.value("room_type").toString());
        roomTypeItem->setForeground(!isAvailable ? Qt::red : Qt::black);
        m_roomModel->setItem(row, 1, roomTypeItem);

        QStandardItem* priceItem = new QStandardItem(
            QString::number(result.value("price_per_night").toDouble(), 'f', 2));
        priceItem->setForeground(!isAvailable ? Qt::red : Qt::black);
        priceItem->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);
        m_roomModel->setItem(row, 2, priceItem);

        QStandardItem* hotelItem = new QStandardItem(result.value("hotel_name").toString());
        hotelItem->setForeground(!isAvailable ? Qt::red : Qt::black);
        m_roomModel->setItem(row, 3, hotelItem);

        QStandardItem* cityItem = new QStandardItem(result.value("city").toString());
        cityItem->setForeground(!isAvailable ? Qt::red : Qt::black);
        m_roomModel->setItem(row, 4, cityItem);

        QStandardItem* capacityItem = new QStandardItem(result.value("capacity").toString());
        capacityItem->setForeground(!isAvailable ? Qt::red : Qt::black);
        capacityItem->setTextAlignment(Qt::AlignCenter | Qt::AlignVCenter);
        m_roomModel->setItem(row, 5, capacityItem);

        QStandardItem* floorItem = new QStandardItem(result.value("floor").toString());
        floorItem->setForeground(!isAvailable ? Qt::red : Qt::black);
        floorItem->setTextAlignment(Qt::AlignCenter | Qt::AlignVCenter);
        m_roomModel->setItem(row, 6, floorItem);

        QStandardItem* statusItem = new QStandardItem(isAvailable ? "Доступен" : "На ремонте");
        statusItem->setForeground(isAvailable ? Qt::darkGreen : Qt::red);
        statusItem->setTextAlignment(Qt::AlignCenter | Qt::AlignVCenter);
        if (m_roomModel->columnCount() < 8) {
            m_roomModel->setColumnCount(8);
            m_roomModel->setHorizontalHeaderItem(7, new QStandardItem("Статус"));
        }
        m_roomModel->setItem(row, 7, statusItem);

        row++;
    }

    ui->roomsTableView->resizeColumnsToContents();
    statusBar()->showMessage(QString("Найдено номеров: %1").arg(row), 2000);
}

void MainWindow::onBookRoom()
{
    if (m_selectedRoomId == -1) {
        QMessageBox::warning(this, "Ошибка", "Выберите номер для бронирования");
        return;
    }

    QDate checkIn = ui->checkInDateEdit->date();
    QDate checkOut = ui->checkOutDateEdit->date();
    int guests = ui->guestsSpinBox->value();

    if (!validateDates(checkIn, checkOut)) {
        return;
    }

    if (m_currentUserEmail.isEmpty()) {
        QMessageBox::warning(this, "Ошибка", "Пожалуйста, войдите в систему");
        return;
    }

    QString clientEmail = m_currentUserEmail;
    QString clientFirstName = ui->firstNameEdit->text().trimmed();
    QString clientLastName = ui->lastNameEdit->text().trimmed();
    QString clientPhone = ui->phoneEdit->text().trimmed();


    QString roomAvailabilityQuery = QString(
        "SELECT is_available FROM Rooms WHERE id = %1")
        .arg(m_selectedRoomId);

    QSqlQuery roomAvailabilityResult = m_db.executeSelect(roomAvailabilityQuery);
    if (roomAvailabilityResult.next()) {
        bool isAvailable = roomAvailabilityResult.value("is_available").toBool();
        if (!isAvailable) {
            QMessageBox::warning(this, "Ошибка",
                "Номер временно недоступен (находится на ремонте или обслуживании)");
            onSearchRooms();
            return;
        }
    }

    QString availabilityQuery = QString(
        "SELECT COUNT(*) as count FROM Bookings "
        "WHERE room_id = %1 "
        "AND status IN ('pending', 'confirmed', 'checked_in') "
        "AND NOT (check_out_date <= '%2' OR check_in_date >= '%3')")
        .arg(m_selectedRoomId)
        .arg(checkIn.toString("yyyy-MM-dd"))
        .arg(checkOut.toString("yyyy-MM-dd"));

    QSqlQuery availabilityResult = m_db.executeSelect(availabilityQuery);
    if (availabilityResult.next() && availabilityResult.value("count").toInt() > 0) {
        QMessageBox::warning(this, "Ошибка", "Номер уже забронирован на выбранные даты");
        onSearchRooms();
        return;
    }

    int nights = checkIn.daysTo(checkOut);
    QString priceQuery = QString(
        "SELECT price_per_night FROM Rooms WHERE id = %1")
        .arg(m_selectedRoomId);

    QSqlQuery priceResult = m_db.executeSelect(priceQuery);
    double pricePerNight = 0;
    if (priceResult.next()) {
        pricePerNight = priceResult.value("price_per_night").toDouble();
    }

    double totalPrice = pricePerNight * nights;

    QString getClientIdQuery = "SELECT id FROM Clients WHERE email = ?";
    QVector<QVariant> clientIdParams;
    clientIdParams << clientEmail;

    QSqlQuery clientIdResult = m_db.executePreparedSelect(getClientIdQuery, clientIdParams);
    int clientId = -1;
    if (clientIdResult.next()) {
        clientId = clientIdResult.value("id").toInt();
    }

    if (clientId == -1) {
        QMessageBox::critical(this, "Ошибка",
            QString("Пользователь с email '%1' не найден в базе данных").arg(clientEmail));
        return;
    }

    if (!m_db.beginTransaction()) {
        QMessageBox::critical(this, "Ошибка", "Не удалось начать транзакцию");
        return;
    }

    try {
        QString bookingQuery =
            "INSERT INTO Bookings (client_id, room_id, check_in_date, check_out_date, "
            "guests_count, total_price, status, booking_date) "
            "VALUES (?, ?, ?, ?, ?, ?, 'confirmed', GETDATE()); "
            "SELECT SCOPE_IDENTITY() as booking_id;";

        QVector<QVariant> bookingParams;
        bookingParams << clientId << m_selectedRoomId
            << checkIn.toString("yyyy-MM-dd")
            << checkOut.toString("yyyy-MM-dd")
            << guests << totalPrice;

        QSqlQuery bookingResult = m_db.executePreparedSelect(bookingQuery, bookingParams);
        int bookingId = -1;
        if (bookingResult.next()) {
            bookingId = bookingResult.value("booking_id").toInt();
        }

        if (bookingId == -1) {
            throw std::runtime_error("Не удалось получить ID бронирования");
        }

        QString paymentQuery = QString(
            "INSERT INTO Payments (booking_id, amount, method, status, payment_date) "
            "VALUES (%1, %2, 'card', 'completed', GETDATE())")
            .arg(bookingId)
            .arg(totalPrice);

        if (!m_db.executeQuery(paymentQuery)) {
            throw std::runtime_error("Ошибка при создании платежа");
        }

        if (!m_db.commitTransaction()) {
            throw std::runtime_error("Ошибка при коммите транзакции");
        }

        QMessageBox::information(this, "Успех",
            QString("Бронирование успешно!\n"
                "Номер бронирования: %1\n"
                "Даты: %2 - %3\n"
                "Ночей: %4\n"
                "Гостей: %5\n"
                "Стоимость: %6 руб.")
            .arg(bookingId)
            .arg(checkIn.toString("dd.MM.yyyy"))
            .arg(checkOut.toString("dd.MM.yyyy"))
            .arg(nights)
            .arg(guests)
            .arg(QString::number(totalPrice, 'f', 2)));

        onSearchRooms();
        loadCurrentUserBookings();

        ui->selectedRoomLabel->setText("Выберите номер на вкладке 'Поиск'");
        ui->selectedRoomLabel->setStyleSheet(
            "QLabel {"
            "    padding: 8px;"
            "    border: 1px solid #ccc;"
            "    border-radius: 4px;"
            "    background-color: #f9f9f9;"
            "}"
        );

        m_selectedRoomId = -1;

    }
    catch (const std::exception& e) {
        m_db.rollbackTransaction();
        QMessageBox::critical(this, "Ошибка", QString("Ошибка бронирования: %1").arg(e.what()));
    }
}

void MainWindow::onCancelBooking()
{
    QModelIndexList selected = ui->bookingsTableView->selectionModel()->selectedRows();
    if (selected.isEmpty()) {
        QMessageBox::warning(this, "Ошибка", "Выберите бронирование для отмены");
        return;
    }

    int row = selected.first().row();
    int bookingId = m_bookingModel->item(row, 0)->text().toInt();
    QString status = m_bookingModel->item(row, 5)->text();

    if (status == "cancelled") {
        QMessageBox::information(this, "Информация", "Бронирование уже отменено");
        return;
    }

    if (status == "completed") {
        QMessageBox::warning(this, "Ошибка", "Нельзя отменить завершенное бронирование");
        return;
    }

    int reply = QMessageBox::question(this, "Подтверждение",
        QString("Отменить бронирование #%1?").arg(bookingId),
        QMessageBox::Yes | QMessageBox::No);

    if (reply == QMessageBox::Yes) {
        QString query = "UPDATE Bookings SET status = 'cancelled' WHERE id = ?";
        QVector<QVariant> params;
        params << bookingId;

        if (m_db.executePreparedQuery(query, params)) {
            QMessageBox::information(this, "Успех", "Бронирование отменено");
            loadCurrentUserBookings();
            onSearchRooms();
        }
        else {
            QMessageBox::critical(this, "Ошибка", "Не удалось отменить бронирование");
        }
    }
}

void MainWindow::onFilterChanged()
{
    QString cityFilter = ui->cityComboBox->currentText();
    QString starsFilter = ui->starsComboBox->currentText();

    m_hotelModel->removeRows(0, m_hotelModel->rowCount());

    QString query = "SELECT name, city, country, stars, phone, email "
        "FROM Hotels WHERE 1=1";

    if (cityFilter != "Все города") {
        QStringList parts = cityFilter.split(", ");
        if (parts.size() >= 1) {
            query += " AND city = '" + parts[0].replace("'", "''") + "'";
        }
    }

    if (starsFilter != "Все") {
        query += " AND stars = " + starsFilter.left(1);
    }

    query += " ORDER BY stars DESC, name";

    QSqlQuery result = m_db.executeSelect(query);

    int row = 0;
    while (result.next()) {
        m_hotelModel->insertRow(row);

        QStandardItem* nameItem = new QStandardItem(result.value("name").toString());
        nameItem->setForeground(Qt::black);
        m_hotelModel->setItem(row, 0, nameItem);

        QStandardItem* cityItem = new QStandardItem(result.value("city").toString());
        cityItem->setForeground(Qt::black);
        m_hotelModel->setItem(row, 1, cityItem);

        QStandardItem* countryItem = new QStandardItem(result.value("country").toString());
        countryItem->setForeground(Qt::black);
        m_hotelModel->setItem(row, 2, countryItem);

        QStandardItem* starsItem = new QStandardItem(result.value("stars").toString());
        starsItem->setForeground(Qt::black);
        m_hotelModel->setItem(row, 3, starsItem);

        QStandardItem* phoneItem = new QStandardItem(result.value("phone").toString());
        phoneItem->setForeground(Qt::black);
        m_hotelModel->setItem(row, 4, phoneItem);

        QStandardItem* emailItem = new QStandardItem(result.value("email").toString());
        emailItem->setForeground(Qt::black);
        m_hotelModel->setItem(row, 5, emailItem);

        row++;
    }

    ui->hotelsTableView->resizeColumnsToContents();
    statusBar()->showMessage(QString("Найдено отелей: %1").arg(row), 2000);
}

void MainWindow::updateRoomDetails(int roomId)
{
    QString query = QString(
        "SELECT a.name, a.description "
        "FROM Rooms r "
        "JOIN RoomTypes rt ON r.room_type_id = rt.id "
        "JOIN RoomType_Amenities ra ON rt.id = ra.room_type_id "
        "JOIN Amenities a ON ra.amenity_id = a.id "
        "WHERE r.id = %1")
        .arg(roomId);

    QSqlQuery result = m_db.executeSelect(query);

    QStringList amenities;
    while (result.next()) {
        QString name = result.value("name").toString();
        QString description = result.value("description").toString();
        if (!description.isEmpty()) {
            amenities << QString("%1 (%2)").arg(name).arg(description);
        }
        else {
            amenities << name;
        }
    }

    if (amenities.isEmpty()) {
        ui->amenitiesTextEdit->setPlainText("Нет информации об удобствах");
    }
    else {
        ui->amenitiesTextEdit->setPlainText(amenities.join("\n"));
    }
}

void MainWindow::onDateChanged()
{
    onSearchRooms();
}

bool MainWindow::validateDates(const QDate& checkIn, const QDate& checkOut)
{
    if (checkIn < QDate::currentDate()) {
        QMessageBox::warning(this, "Ошибка", "Дата заезда не может быть в прошлом");
        return false;
    }

    if (checkIn >= checkOut) {
        QMessageBox::warning(this, "Ошибка", "Дата выезда должна быть позже даты заезда");
        return false;
    }

    if (checkIn.daysTo(checkOut) > 30) {
        QMessageBox::warning(this, "Ошибка", "Максимальный срок проживания - 30 дней");
        return false;
    }

    return true;
}