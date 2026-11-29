
#include "ClientHandler.h"

// Hàm khởi tạo: gắn socket của client với các slot đọc dữ liệu và ngắt kết nối (Checkpoint 1.2)
ClientHandler::ClientHandler(QTcpSocket* socket,
    QObject* parent)
    : QObject(parent), socket(socket)
{
    // Khi client gửi dữ liệu lên -> gọi readData() để gom vào buffer
    connect(socket, &QTcpSocket::readyRead,
        this, &ClientHandler::readData);

    // Khi client đóng ứng dụng hoặc rớt mạng -> gọi handleDisconnect()
    connect(socket, &QTcpSocket::disconnected,
        this, &ClientHandler::handleDisconnect);
}

QTcpSocket* ClientHandler::getSocket() const
{
    return socket;
}

// Đọc luồng byte TCP vào bộ đệm và tách từng gói tin JSON theo ký tự xuống dòng '\n' (Checkpoint 1.2)
void ClientHandler::readData()
{
    // Đọc toàn bộ byte hiện có trong socket nối tiếp vào buffer
    buffer.append(socket->readAll());

    // Xử lý trường hợp gói tin đến từng phần hoặc nhiều dòng JSON dính liền nhau
    while (buffer.contains('\n')) {

        int position = buffer.indexOf('\n');

        // Cắt lấy 1 dòng JSON hoàn chỉnh từ đầu buffer tới trước dấu '\n'
        QByteArray message = buffer.left(position).trimmed();

        // Xóa dòng vừa đọc khỏi buffer
        buffer.remove(0, position + 1);

        if (!message.isEmpty()) {
            // Phát signal báo cho ChatServer xử lý dòng JSON này
            emit messageReceived(this, message);
        }
    }
}

// Báo cho ChatServer biết client này đã ngắt kết nối để xóa khỏi danh sách (Checkpoint 1.3)
void ClientHandler::handleDisconnect()
{
    emit clientDisconnected(this);
}
