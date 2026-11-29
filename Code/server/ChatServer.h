
#ifndef CHATSERVER_H
#define CHATSERVER_H

#include "ConnectionManager.h"
#include "../shared/Protocol.h"
#include <QJsonObject>
#include <QObject>      
#include <QTcpServer>   
#include <QTcpSocket>   
#include <QList>         
#include <QHostAddress>  
#include <QDebug>
#include "ClientHandler.h"

class UserManager;
class ConversationManager;
class MessageManager;

// Lớp TCP Server chính: lắng nghe kết nối, quản lý nhiều client và định tuyến request/event (Checkpoint 1.1 -> 1.6)
class ChatServer : public QObject
{
    Q_OBJECT

public:

    explicit ChatServer(QObject* parent = nullptr);

    ~ChatServer();

    // Kết nối Server với các tầng nghiệp vụ Database/Auth (NV2) và Message (NV3) (Checkpoint 1.5)
    void setManagers(UserManager* userMgr,
                     ConversationManager* convMgr,
                     MessageManager* msgMgr);

    QString errorString() const;

    // Đăng ký ánh xạ userId -> socket vào ConnectionManager (Checkpoint 1.4)
    bool registerUser(const QString& userId, QTcpSocket* socket);

    // Gửi gói tin tới một user cụ thể thông qua ConnectionManager (Checkpoint 1.4)
    bool sendToUser(const QString& userId,
        const QByteArray& message);

    // Khởi động TCP Server lắng nghe tại host và port cấu hình (Checkpoint 1.1)
    bool startServer(const QHostAddress& host, int port);

    // Dừng Server và ngắt toàn bộ kết nối client an toàn (Checkpoint 1.1 & 1.3)
    void stopServer();

    bool isRunning() const;

    int clientCount() const;

signals:
    void clientRequestReceived(
        QTcpSocket* socket,
        const QJsonObject& request
    );
    void serverStarted(quint16 port);

    void serverStopped();

    void clientConnected(QTcpSocket* socket);

    void clientDisconnected(QTcpSocket* socket);

    void clientMessageReceived(QTcpSocket* socket,
        const QByteArray& message);

private slots:
    // Xử lý khi có client mới kết nối tới QTcpServer (Checkpoint 1.2 & 1.3)
    void handleNewConnection();

private:
    // Bộ định tuyến Request Router: phân loại type và gọi Manager tương ứng (Checkpoint 1.5)
    void routeRequest(QTcpSocket* socket, const QJsonObject& request);

    // Đóng gói JSON theo Protocol và gửi kèm ký tự '\n' về cho client (Checkpoint 1.2 & 1.5)
    void sendJsonToSocket(QTcpSocket* socket, const QJsonObject& obj);

    QTcpServer* server;                     // Đối tượng QTcpServer lắng nghe kết nối TCP

    QList<ClientHandler*> clients;          // Danh sách quản lý nhiều client kết nối đồng thời (Checkpoint 1.3)

    ConnectionManager* connectionManager;   // Quản lý ánh xạ userId -> socket để gửi event đúng người (Checkpoint 1.4)

    UserManager* userManager = nullptr;                 // Quản lý đăng ký, đăng nhập, tìm user (NV2)
    ConversationManager* conversationManager = nullptr; // Quản lý danh sách hội thoại và thành viên (NV2)
    MessageManager* messageManager = nullptr;           // Quản lý gửi tin, lịch sử, reply, forward (NV3)
};

#endif // CHATSERVER_H
