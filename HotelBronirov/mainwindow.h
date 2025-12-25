#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QStandardItemModel>
#include <QDateTime>
#include "database.h"

QT_BEGIN_NAMESPACE
namespace Ui {
    class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget* parent = nullptr);
    ~MainWindow();

    void setCurrentUserEmail(const QString& email);

private slots:
    void onSearchRooms();
    void onBookRoom();
    void onCancelBooking();
    void onFilterChanged();
    void onRoomSelected(const QModelIndex& index);
    void onDateChanged();

private:
    Ui::MainWindow* ui;
    Database& m_db;
    QStandardItemModel* m_hotelModel;
    QStandardItemModel* m_roomModel;
    QStandardItemModel* m_bookingModel;

    int m_selectedRoomId;
    QString m_currentUserEmail;

    QStringList m_cachedCities;
    QDateTime m_lastCacheUpdate;

    void loadHotels();
    void updateRoomDetails(int roomId);

    bool validateDates(const QDate& checkIn, const QDate& checkOut);

    void loadCurrentUserBookings();
    QString getCurrentUserEmail() const;
};

#endif