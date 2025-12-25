#include "hotel.h"

Hotel::Hotel(QObject* parent) : QObject(parent),
m_id(-1), m_stars(0) {
}

Hotel::Hotel(int id, const QString& name, const QString& country,
    const QString& city, const QString& address,
    const QString& description, int stars,
    const QString& phone, const QString& email,
    QObject* parent) : QObject(parent),
    m_id(id), m_name(name), m_country(country), m_city(city),
    m_address(address), m_description(description), m_stars(stars),
    m_phone(phone), m_email(email) {
}

Room::Room(QObject* parent) : QObject(parent),
m_id(-1), m_hotelId(-1), m_roomTypeId(-1), m_floor(0),
m_pricePerNight(0.0), m_isAvailable(false), m_capacity(1) {
}

Room::Room(int id, int hotelId, int roomTypeId, const QString& roomNumber,
    int floor, double pricePerNight, bool isAvailable, int capacity,
    const QString& roomTypeName, const QString& hotelName,
    const QString& amenities, QObject* parent) : QObject(parent),
    m_id(id), m_hotelId(hotelId), m_roomTypeId(roomTypeId),
    m_roomNumber(roomNumber), m_floor(floor), m_pricePerNight(pricePerNight),
    m_isAvailable(isAvailable), m_capacity(capacity),
    m_roomTypeName(roomTypeName), m_hotelName(hotelName),
    m_amenities(amenities) {
}