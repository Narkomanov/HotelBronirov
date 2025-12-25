#ifndef ROOMLISTMODEL_H
#define ROOMLISTMODEL_H

#include <QAbstractListModel>
#include <QList>

class Room;

class RoomListModel : public QAbstractListModel
{
    Q_OBJECT
        Q_PROPERTY(int roomCount READ getRoomCount NOTIFY roomCountChanged)

public:
    enum Roles {
        IdRole = Qt::UserRole + 1,
        RoomNumberRole,
        RoomTypeNameRole,
        CapacityRole,
        PricePerNightRole,
        IsAvailableRole,
        AmenitiesRole,
        HotelNameRole,
        HotelIdRole,
        RoomTypeIdRole,
        FloorRole
    };

    explicit RoomListModel(QObject* parent = nullptr);
    ~RoomListModel();
    int rowCount(const QModelIndex& parent = QModelIndex()) const override;
    QVariant data(const QModelIndex& index, int role = Qt::DisplayRole) const override;
    QHash<int, QByteArray> roleNames() const override;

    void addRoom(Room* room);
    void addRoom(int id, int hotelId, int roomTypeId,
        const QString& roomNumber, int floor,
        double pricePerNight, bool isAvailable, int capacity,
        const QString& roomTypeName = "",
        const QString& hotelName = "",
        const QString& amenities = "");
    void clear();
    Room* getRoom(int index) const;
    QList<Room*> getRooms() const;
    int getRoomCount() const;

signals:
    void roomCountChanged();

private:
    QList<Room*> m_rooms;
};

#endif