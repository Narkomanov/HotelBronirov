#ifndef HOTELLISTMODEL_H
#define HOTELLISTMODEL_H

#include <QAbstractListModel>
#include <QList>

class Hotel;

class HotelListModel : public QAbstractListModel
{
    Q_OBJECT
        Q_PROPERTY(int hotelCount READ getHotelCount NOTIFY hotelCountChanged)

public:
    enum Roles {
        IdRole = Qt::UserRole + 1,
        NameRole,
        CountryRole,
        CityRole,
        AddressRole,
        DescriptionRole,
        StarsRole,
        PhoneRole,
        EmailRole
    };

    explicit HotelListModel(QObject* parent = nullptr);
    ~HotelListModel();

    int rowCount(const QModelIndex& parent = QModelIndex()) const override;
    QVariant data(const QModelIndex& index, int role = Qt::DisplayRole) const override;
    QHash<int, QByteArray> roleNames() const override;

    void addHotel(Hotel* hotel);
    void addHotel(int id, const QString& name, const QString& country,
        const QString& city, const QString& address,
        const QString& description, int stars,
        const QString& phone, const QString& email);
    void clear();
    Hotel* getHotel(int index) const;
    QList<Hotel*> getHotels() const;
    int getHotelCount() const;

signals:
    void hotelCountChanged();

private:
    QList<Hotel*> m_hotels;
};

#endif