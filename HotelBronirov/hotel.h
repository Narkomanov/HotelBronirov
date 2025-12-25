#ifndef HOTEL_H
#define HOTEL_H

#include <QObject>
#include <QString>
#include <QDate>

class Hotel : public QObject
{
    Q_OBJECT
public:
    explicit Hotel(QObject* parent = nullptr);

    Hotel(int id, const QString& name, const QString& country,
        const QString& city, const QString& address,
        const QString& description, int stars,
        const QString& phone, const QString& email,
        QObject* parent = nullptr);

    ~Hotel() = default;

    int id() const { return m_id; }
    QString name() const { return m_name; }
    QString country() const { return m_country; }
    QString city() const { return m_city; }
    QString address() const { return m_address; }
    QString description() const { return m_description; }
    int stars() const { return m_stars; }
    QString phone() const { return m_phone; }
    QString email() const { return m_email; }

private:
    int m_id;
    QString m_name;
    QString m_country;
    QString m_city;
    QString m_address;
    QString m_description;
    int m_stars;
    QString m_phone;
    QString m_email;
};

class Room : public QObject
{
    Q_OBJECT
public:
    explicit Room(QObject* parent = nullptr);

    Room(int id, int hotelId, int roomTypeId, const QString& roomNumber,
        int floor, double pricePerNight, bool isAvailable, int capacity,
        const QString& roomTypeName, const QString& hotelName,
        const QString& amenities, QObject* parent = nullptr);

    ~Room() = default;

    int id() const { return m_id; }
    int hotelId() const { return m_hotelId; }
    int roomTypeId() const { return m_roomTypeId; }
    QString roomNumber() const { return m_roomNumber; }
    int floor() const { return m_floor; }
    double pricePerNight() const { return m_pricePerNight; }
    bool isAvailable() const { return m_isAvailable; }
    QString roomTypeName() const { return m_roomTypeName; }
    QString hotelName() const { return m_hotelName; }
    QString amenities() const { return m_amenities; }
    int capacity() const { return m_capacity; }

private:
    int m_id;
    int m_hotelId;
    int m_roomTypeId;
    QString m_roomNumber;
    int m_floor;
    double m_pricePerNight;
    bool m_isAvailable;
    QString m_roomTypeName;
    QString m_hotelName;
    QString m_amenities;
    int m_capacity;
};

#endif