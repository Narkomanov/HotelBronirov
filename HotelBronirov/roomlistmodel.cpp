#include "roomlistmodel.h"
#include "hotel.h"

RoomListModel::RoomListModel(QObject* parent)
    : QAbstractListModel(parent)
{
}

RoomListModel::~RoomListModel()
{
    qDeleteAll(m_rooms);
    m_rooms.clear();
}

int RoomListModel::rowCount(const QModelIndex& parent) const
{
    Q_UNUSED(parent)
        if (parent.isValid())
            return 0;
    return m_rooms.size();
}

QVariant RoomListModel::data(const QModelIndex& index, int role) const
{
    if (!index.isValid() || index.row() >= m_rooms.size())
        return QVariant();

    Room* room = m_rooms.at(index.row());

    switch (role) {
    case IdRole:
        return room->id();
    case RoomNumberRole:
        return room->roomNumber();
    case RoomTypeNameRole:
        return room->roomTypeName();
    case CapacityRole:
        return room->capacity();
    case PricePerNightRole:
        return room->pricePerNight();
    case IsAvailableRole:
        return room->isAvailable();
    case AmenitiesRole:
        return room->amenities();
    case HotelNameRole:
        return room->hotelName();
    case HotelIdRole:
        return room->hotelId();
    case RoomTypeIdRole:
        return room->roomTypeId();
    case FloorRole:
        return room->floor();
    default:
        return QVariant();
    }
}

QHash<int, QByteArray> RoomListModel::roleNames() const
{
    QHash<int, QByteArray> roles;
    roles[IdRole] = "roomId";
    roles[RoomNumberRole] = "roomNumber";
    roles[RoomTypeNameRole] = "roomTypeName";
    roles[CapacityRole] = "capacity";
    roles[PricePerNightRole] = "pricePerNight";
    roles[IsAvailableRole] = "isAvailable";
    roles[AmenitiesRole] = "amenities";
    roles[HotelNameRole] = "hotelName";
    roles[HotelIdRole] = "hotelId";
    roles[RoomTypeIdRole] = "roomTypeId";
    roles[FloorRole] = "floor";
    return roles;
}

void RoomListModel::addRoom(Room* room)
{
    if (!room) return;

    beginInsertRows(QModelIndex(), m_rooms.size(), m_rooms.size());
    m_rooms.append(room);
    endInsertRows();
}

void RoomListModel::addRoom(int id, int hotelId, int roomTypeId,
    const QString& roomNumber, int floor,
    double pricePerNight, bool isAvailable, int capacity,
    const QString& roomTypeName,
    const QString& hotelName,
    const QString& amenities)
{
    Room* room = new Room(id, hotelId, roomTypeId, roomNumber, floor,
        pricePerNight, isAvailable, capacity, roomTypeName,
        hotelName, amenities, this);
    addRoom(room);
}

void RoomListModel::clear()
{
    if (m_rooms.isEmpty())
        return;

    beginResetModel();
    qDeleteAll(m_rooms);
    m_rooms.clear();
    endResetModel();
}

Room* RoomListModel::getRoom(int index) const
{
    if (index >= 0 && index < m_rooms.size()) {
        return m_rooms.at(index);
    }
    return nullptr;
}

QList<Room*> RoomListModel::getRooms() const
{
    return m_rooms;
}

int RoomListModel::getRoomCount() const
{
    return m_rooms.size();
}