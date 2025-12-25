#include "hotellistmodel.h"
#include "hotel.h"

HotelListModel::HotelListModel(QObject* parent)
    : QAbstractListModel(parent)
{
}

HotelListModel::~HotelListModel()
{
    qDeleteAll(m_hotels);
    m_hotels.clear();
}

int HotelListModel::rowCount(const QModelIndex& parent) const
{
    Q_UNUSED(parent)
        if (parent.isValid())
            return 0;
    return m_hotels.size();
}

QVariant HotelListModel::data(const QModelIndex& index, int role) const
{
    if (!index.isValid() || index.row() >= m_hotels.size())
        return QVariant();

    Hotel* hotel = m_hotels.at(index.row());

    switch (role) {
    case IdRole:
        return hotel->id();
    case NameRole:
        return hotel->name();
    case CountryRole:
        return hotel->country();
    case CityRole:
        return hotel->city();
    case AddressRole:
        return hotel->address();
    case StarsRole:
        return hotel->stars();
    case DescriptionRole:
        return hotel->description();
    case PhoneRole:
        return hotel->phone();
    case EmailRole:
        return hotel->email();
    default:
        return QVariant();
    }
}

QHash<int, QByteArray> HotelListModel::roleNames() const
{
    QHash<int, QByteArray> roles;
    roles[IdRole] = "hotelId";
    roles[NameRole] = "hotelName";
    roles[CountryRole] = "country";
    roles[CityRole] = "city";
    roles[AddressRole] = "address";
    roles[StarsRole] = "stars";
    roles[DescriptionRole] = "description";
    roles[PhoneRole] = "phone";
    roles[EmailRole] = "email";
    return roles;
}

void HotelListModel::addHotel(Hotel* hotel)
{
    if (!hotel) return;

    beginInsertRows(QModelIndex(), m_hotels.size(), m_hotels.size());
    m_hotels.append(hotel);
    endInsertRows();
}

void HotelListModel::addHotel(int id, const QString& name, const QString& country,
    const QString& city, const QString& address,
    const QString& description, int stars,
    const QString& phone, const QString& email)
{
    Hotel* hotel = new Hotel(id, name, country, city, address,
        description, stars, phone, email, this);
    addHotel(hotel);
}

void HotelListModel::clear()
{
    if (m_hotels.isEmpty())
        return;

    beginResetModel();
    qDeleteAll(m_hotels);
    m_hotels.clear();
    endResetModel();
}

Hotel* HotelListModel::getHotel(int index) const
{
    if (index >= 0 && index < m_hotels.size()) {
        return m_hotels.at(index);
    }
    return nullptr;
}

QList<Hotel*> HotelListModel::getHotels() const
{
    return m_hotels;
}

int HotelListModel::getHotelCount() const
{
    return m_hotels.size();
}