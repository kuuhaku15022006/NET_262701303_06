
#include "ConnectionManager.h"

ConnectionManager::ConnectionManager(QObject* parent)
    : QObject(parent)
{
}

// Gắn userId với socket tương ứng khi người dùng đăng nhập thành công (Checkpoint 1.4)
bool ConnectionManager::addConnection(
    const QString& userId, QTcpSocket* socket)
{
    if (userId.isEmpty() || socket == nullptr)
        return false;

    if (socket->state() != QAbstractSocket::ConnectedState)
        return false;

    // Nếu socket này trước đó từng gắn với phiên cũ thì dọn trước khi cập nhật
    removeSocket(socket);

    connections.insert(userId, socket);

    return true;
}

// Xóa user khỏi danh sách online theo userId (Checkpoint 1.4)
void ConnectionManager::removeConnection(
    const QString& userId)
{
    connections.remove(userId);
}

// Dọn dẹp socket khỏi bảng băm khi client bị ngắt kết nối đột ngột (Checkpoint 1.3 & 1.4)
void ConnectionManager::removeSocket(QTcpSocket* socket)
{
    for (auto it = connections.begin();
        it != connections.end(); )
    {
        if (it.value() == socket)

            it = connections.erase(it);
        else

            ++it;
    }
}


// Định tuyến gửi gói tin JSON (kèm ký tự '\n') tới đúng userId, không broadcast nhầm (Checkpoint 1.4)
bool ConnectionManager::sendToUser(
    const QString& userId, const QByteArray& message)
{
    QTcpSocket* socket = connections.value(userId, nullptr);

    // Nếu user không online hoặc socket đã đóng thì bỏ qua
    if (socket == nullptr)
        return false;

    if (socket->state() != QAbstractSocket::ConnectedState)
        return false;

    if (message.isEmpty())
        return false;

    // Thêm ký tự xuống dòng '\n' theo đúng chuẩn Newline-delimited JSON Protocol
    QByteArray data = message + '\n';

    qint64 bytesWritten = socket->write(data);

    return bytesWritten == data.size();
}


QTcpSocket* ConnectionManager::getSocket(
    const QString& userId) const
{
    return connections.value(userId, nullptr);
}

// Tìm userId tương ứng với socket đang gửi yêu cầu lên Server (Checkpoint 1.4 & 1.5)
QString ConnectionManager::getUserId(QTcpSocket* socket) const
{
    for (auto it = connections.constBegin(); it != connections.constEnd(); ++it) {
        if (it.value() == socket)
            return it.key();
    }
    return QString();
}

int ConnectionManager::connectionCount() const
{
    return connections.size();
}
