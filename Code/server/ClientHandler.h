
#ifndef CLIENTHANDLER_H
#define CLIENTHANDLER_H

#include <QObject>     
#include <QTcpSocket> 
#include <QByteArray>  

// Lớp quản lý kết nối của từng Client riêng biệt trên Server (Checkpoint 1.2 & 1.3)
class ClientHandler : public QObject
{
    Q_OBJECT

public:
    explicit ClientHandler(QTcpSocket* socket,
        QObject* parent = nullptr);

    // Lấy con trỏ QTcpSocket của client này
    QTcpSocket* getSocket() const;

signals:
    // Phát tín hiệu khi đọc đủ 1 dòng JSON hoàn chỉnh (ngăn cách bởi '\n') (Checkpoint 1.2)
    void messageReceived(ClientHandler* client,
        const QByteArray& message);

    // Phát tín hiệu khi client ngắt kết nối để Server dọn dẹp (Checkpoint 1.3)
    void clientDisconnected(ClientHandler* client);

private slots:
    // Đọc dữ liệu byte từ socket khi có tín hiệu readyRead (Checkpoint 1.2)
    void readData();

    // Xử lý sự kiện socket bị ngắt kết nối (Checkpoint 1.3)
    void handleDisconnect();

private:
    QTcpSocket* socket; // Socket kết nối với client

    QByteArray buffer;  // Bộ đệm gom dữ liệu TCP để tách theo từng dòng '\n' (Checkpoint 1.2)
};

#endif // CLIENTHANDLER_H
