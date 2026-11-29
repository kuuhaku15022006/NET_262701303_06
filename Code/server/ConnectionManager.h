
#ifndef CONNECTIONMANAGER_H
#define CONNECTIONMANAGER_H

#include <QObject>     
#include <QTcpSocket>   
#include <QHash>        
#include <QString>     

// Lớp quản lý ánh xạ giữa User ID đã đăng nhập và QTcpSocket để định tuyến gói tin đúng người (Checkpoint 1.4)
class ConnectionManager : public QObject
{
    Q_OBJECT

public:
    explicit ConnectionManager(QObject* parent = nullptr);

    // Lưu liên kết (userId -> socket) sau khi user đăng nhập thành công (Checkpoint 1.4)
    bool addConnection(const QString& userId,
        QTcpSocket* socket);

    // Xóa liên kết theo userId (Checkpoint 1.4)
    void removeConnection(const QString& userId);

    // Xóa liên kết theo con trỏ socket khi client ngắt kết nối (Checkpoint 1.3 & 1.4)
    void removeSocket(QTcpSocket* socket);

    // Gửi dữ liệu (response hoặc event realtime) tới đúng socket của userId chỉ định (Checkpoint 1.4)
    bool sendToUser(const QString& userId,
        const QByteArray& message);

    // Lấy socket hiện tại của một userId
    QTcpSocket* getSocket(const QString& userId) const;

    // Tra cứu ngược từ socket ra userId để biết ai là người gửi request (Checkpoint 1.4 & 1.5)
    QString getUserId(QTcpSocket* socket) const;

    // Đếm tổng số user đang trực tuyến (online)
    int connectionCount() const;

private:
    // Bảng băm lưu ánh xạ: Key = userId, Value = QTcpSocket* (Checkpoint 1.4)
    QHash<QString, QTcpSocket*> connections;
};

#endif // CONNECTIONMANAGER_H
