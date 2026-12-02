# Ứng dụng Desktop Chat Client–Server qua TCP (`NET_262701303_06`)

Ứng dụng nhắn tin desktop xây dựng bằng **C++17** và **Qt6** (`Qt6::Widgets`, `Qt6::Network`, `Qt6::Sql`), hoạt động theo mô hình **TCP Client–Server bất đồng bộ**. Toàn bộ tương tác người dùng cuối được thực hiện trực tiếp trên giao diện đồ họa Qt Widgets.

---

## 1. Tính năng chính

- **Tài khoản & Xác thực:**
  - Đăng ký tài khoản mới (`RegisterWindow`), kiểm tra trùng `username`, yêu cầu mật khẩu tối thiểu 8 ký tự.
  - Bảo mật mật khẩu bằng **SHA-256 kết hợp Salt ngẫu nhiên (`QUuid`)** — không lưu mật khẩu dạng văn bản thuần và không trả hash về Client.
  - Đăng nhập (`LoginWindow`) và tìm kiếm người dùng (`search_users`).
- **Kết nối TCP Client–Server ổn định:**
  - Hỗ trợ nhiều Client kết nối và trò chuyện song song qua Event Loop (`ChatServer` + `ClientHandler` + `ConnectionManager`).
  - Chuẩn giao thức **Newline-delimited JSON** (`QJsonDocument::Compact` + `\n`) kết hợp bộ đệm tách dòng ở cả hai đầu, xử lý chính xác tình huống phân mảnh hoặc dính gói TCP.
  - Tự động khởi chạy `ChatServer` cục bộ kèm cửa sổ console (`--auto`), hỗ trợ lệnh console `start` / `stop` / `exit`.
  - Hỗ trợ kiểm soát **timeout 5 giây** (kết nối & phản hồi) và **tự động kết nối lại (`auto-reconnect`) mỗi 3 giây**, tự động khôi phục phiên đăng nhập khi Server bật lại.
- **Hội thoại & Tương tác tin nhắn Realtime:**
  - Tự động khởi tạo 2 hội thoại mặc định cho người dùng (`Phòng Chat Chung`, `Nhóm Học Tập`).
  - Gửi/nhận tin nhắn thời gian thực (`event: message_received`), hiển thị `username` trên cửa sổ chính và `display_name` của người gửi trong khung chat.
  - **Reply có trích dẫn:** Click chuột phải vào tin nhắn $\rightarrow$ chọn `Reply` (có thanh trích dẫn + nút `Cancel reply`), hiển thị rõ nội dung tin nhắn gốc khi nhắn realtime và khi tải lại lịch sử.
  - **Forward:** Click chuột phải $\rightarrow$ chọn `Forward` để chuyển tiếp tin nhắn sang hội thoại đích khác kèm nhãn `↪ Forwarded`.
  - **Emoji Picker:** Bộ chọn 16 emoji Unicode (`😀 😂 😊 😍 🥰 😎 😭 😡 👍 👎 ❤️ 🔥 🎉 👏 🙏 💯`) chèn trực tiếp vào ô nhập tin nhắn.
  - **Lưu trữ bền vững:** Lịch sử tài khoản, hội thoại và tin nhắn được lưu trong SQL (MySQL qua `QODBC` và tự động dự phòng sang SQLite `chat.db`).

---

## 2. Kiến trúc hệ thống & Cấu trúc thư mục

```text
NET_262701303_06/
├── CMakeLists.txt                       # Cấu hình build 2 target: ChatApplication (Client) & ChatServer (Server)
├── ChatApplication/
│   └── CMakeLists.txt                   # File CMake đồng bộ trong thư mục con
├── Code/
│   ├── server/                          # [NV1] TCP Server, tách dòng gói tin & Request Router
│   │   ├── ChatServer.h / .cpp          # QTcpServer, startServer/stopServer, routeRequest (7 loại request)
│   │   ├── ClientHandler.h / .cpp       # Bộ đệm tách dòng '\n' cho từng socket client
│   │   ├── ConnectionManager.h / .cpp   # Bảng băm ánh xạ userId -> QTcpSocket* định tuyến đúng người
│   │   └── main.cpp                     # Khởi tạo Database, các Manager và console điều khiển Server
│   ├── database/                        # [NV2] Tầng CSDL Qt SQL, xác thực & hội thoại
│   │   ├── code/
│   │   │   ├── database.h / .cpp        # Kết nối MySQL (QODBC) + tự động fallback SQLite (chat.db)
│   │   │   ├── user_manager.h / .cpp    # Đăng ký (SHA-256 + Salt), đăng nhập, tìm kiếm người dùng
│   │   │   ├── conversation_manager.h / .cpp # Quản lý hội thoại, thành viên & hội thoại mặc định
│   │   │   └── main.cpp                 # Chương trình console kiểm thử độc lập tầng Database
│   │   └── sql/01_create_database.sql   # Script khởi tạo tài khoản & schema MySQL
│   ├── shared/                          # [NV3] Model & Protocol dùng chung cho Client và Server
│   │   ├── Message.h                    # Class Message với toJson() và fromJson()
│   │   └── Protocol.h / .cpp            # Namespace Protocol::encode() và Protocol::decode()
│   ├── chatServer/                      # [NV3] Nghiệp vụ tin nhắn
│   │   ├── MessageManager.h
│   │   └── MessageManage.cpp            # send_message, get_history, get_message, reply_message, forward_message
│   ├── client/                          # [NV4] Tầng mạng phía Client
│   │   ├── TCPClient.h / .cpp           # QTcpSocket, framing '\n', 3 QTimer (timeout 5s, reconnect 3s), API nghiệp vụ
│   │   └── main.cpp                     # Bộ test tự động TC-NET-01 -> TC-NET-07 với Mock Server
│   └── GUI/                             # [NV5 & NV6] Giao diện Qt Widgets
│       ├── Login_window/                # LoginWindow & điểm vào main.cpp của Client GUI
│       ├── register_window/             # RegisterWindow (cửa sổ độc lập Qt::Window)
│       ├── main_window/                 # MainWindow (danh sách hội thoại + nhúng khung chat)
│       ├── Chat_window/                 # Widget khung chat ChatWindow
│       └── chat_interaction/            # ChatInteraction (lịch sử, Reply, Forward, Emoji Picker)
└── DOCX/                                # Tài liệu phân công, kịch bản demo và test case
```

---

## 3. Giao thức JSON (Newline-delimited JSON)

Mỗi gói tin là một đối tượng JSON viết trên **1 dòng duy nhất** (`Compact`) và kết thúc bằng ký tự `\n`:

### Request (Client $\rightarrow$ Server)
```json
{"type":"login","request_id":1,"payload":{"username":"chipheo","password":"********"}}
```
Các `type` hỗ trợ: `register`, `login`, `get_conversations`, `get_history`, `send_message`, `forward_message`, `search_users`.

### Response (Server $\rightarrow$ Client)
```json
{"type":"response","request_id":1,"request_type":"login","ok":true,"payload":{"id":1,"user_id":"1","username":"chipheo","display_name":"Chí Phèo","avatar":""},"error":""}
```

### Event Realtime (Server $\rightarrow$ Các thành viên trong hội thoại)
```json
{"type":"event","event":"message_received","payload":{"id":"<uuid>","conversation_id":"1","sender_id":"1","sender_name":"Chí Phèo","content":"Xin chào! 😊","timestamp":"2026-12-02T04:00:00Z","reply_to":null,"forwarded_from":null}}
```

---

## 4. Yêu cầu môi trường & Hướng dẫn chạy dự án

### 4.1. Yêu cầu môi trường
- **Hệ điều hành:** Windows 10 / 11 (64-bit).
- **Công cụ:** Qt 6 (`Qt6::Widgets`, `Qt6::Network`, `Qt6::Sql`), Qt Creator, CMake $\ge$ 3.21, trình biên dịch C++17 (MinGW 64-bit hoặc MSVC).
- **Cơ sở dữ liệu:**
  - Hỗ trợ **MySQL (XAMPP / MySQL Server)** qua driver `QODBC` (`127.0.0.1:3306`, database `chat_tcp`).
  - Nếu máy chưa cài MySQL Connector/ODBC, Server **tự động chuyển sang SQLite (`chat.db`)** và tự khởi tạo đủ 4 bảng (`users`, `conversations`, `conversation_members`, `messages`) để chạy ngay không cần cấu hình thêm.

### 4.2. Cách mở và chạy bằng Qt Creator (Khuyên dùng)
1. Mở **Qt Creator** $\rightarrow$ Chọn **File** $\rightarrow$ **Open File or Project...**
2. Chọn file `CMakeLists.txt` ở thư mục gốc của dự án $\rightarrow$ Chọn Kit **Desktop Qt 6.x** $\rightarrow$ Bấm **Configure Project**.
3. Chọn target **`ChatApplication`** ở góc dưới bên trái rồi bấm **Run (`Ctrl + R`)**:
   - CMake sẽ tự động biên dịch cả `ChatServer.exe` và `ChatApplication.exe`.
   - Khi mở lên, ứng dụng sẽ tự động bật cửa sổ **`ChatServer - TCP Server Console`** (lắng nghe mặc định tại `127.0.0.1:5555`) cùng cửa sổ **`Chat TCP - Login`**.
4. Để test 2 tài khoản nhắn tin realtime với nhau, mở thêm 1 cửa sổ `ChatApplication.exe` thứ 2 trong thư mục `build` (hoặc chạy thêm 1 instance từ Qt Creator).

*(Lưu ý trên Windows: Nếu máy chưa thêm thư mục `bin` của Qt vào biến môi trường `Path`, vui lòng thêm đường dẫn dạng `C:\Qt\6.x.x\mingw_64\bin` vào `System Environment Variables -> Path` hoặc copy các file `Qt6*.dll` vào thư mục `build`).*

### 4.3. Cách build bằng dòng lệnh (PowerShell)
```powershell
cmake -B build -G "Ninja" -DCMAKE_PREFIX_PATH="C:/Qt/6.8.0/mingw_64"
cmake --build build
```
Sau khi build xong, chạy Server và Client:
```powershell
# Terminal 1 - Chạy Server (nhấn Enter để dùng mặc định 127.0.0.1:5555)
.\build\ChatServer.exe

# Terminal 2 - Chạy Giao diện Client
.\build\ChatApplication.exe
```

---

## 5. Hướng dẫn sử dụng nhanh

1. **Đăng ký tài khoản:** Tại cửa sổ `Chat TCP - Login`, bấm **Register** $\rightarrow$ Nhập `Username`, `Password` ($\ge 8$ ký tự), `Display name` $\rightarrow$ Bấm **Register**.
2. **Đăng nhập:** Nhập `Username` và `Password` vừa tạo $\rightarrow$ Bấm **Login** để vào cửa sổ chính `Chat TCP - <username>`.
3. **Nhắn tin & Emoji:** Chọn hội thoại ở cột **Conversations** bên trái (`Phòng Chat Chung` hoặc `Nhóm Học Tập`), bấm biểu tượng **😊** để chèn emoji, gõ tin nhắn và bấm **Send** (hoặc Enter).
4. **Reply & Forward:** Click chuột phải vào bất kỳ tin nhắn nào trong khung lịch sử:
   - Chọn **Reply** để trả lời có trích dẫn nội dung tin nhắn gốc (có nút `Cancel reply` để hủy).
   - Chọn **Forward** để chọn hội thoại đích cần chuyển tiếp.
5. **Kiểm thử Auto-Reconnect:** Gõ `stop` trên cửa sổ `ChatServer Console` để dừng Server (giao diện Client lập tức chuyển trạng thái đỏ và khóa nút `Send`), sau đó gõ `start` để bật lại Server — sau 3 giây Client sẽ tự động kết nối lại (`Connected` màu xanh lá) và khôi phục phiên chat.

---

## 6. Thành viên nhóm & Phân công

| NV | Thành viên | Phạm vi phụ trách |
| :---: | :--- | :--- |
| **1** | **Nguyễn Thái Nguyên** *(tiếp nhận từ Lê Phạm Đức Thịnh)* | TCP Server (`ChatServer`, `ClientHandler`, `ConnectionManager`, Request Router `routeRequest`) |
| **2** | **Ngô Quang Văn** | Database Qt SQL (MySQL QODBC / SQLite `chat.db`), schema 4 bảng, `UserManager`, `ConversationManager` |
| **3** | **Kim Nhựt Hoàng** | Shared Model (`Message`), JSON `Protocol` (`encode`/`decode`), `MessageManager` (Send/History/Reply/Forward) |
| **4** | **Nguyễn Thái Nguyên** | `TCPClient` (framing `\n`, timeout 5s, auto-reconnect 3s, API mạng); tổng hợp, chuẩn hóa & tích hợp mã nguồn toàn dự án, cấu hình CMake, viết `README.md` |
| **5** | **Nguyễn Anh Khôi** | Giao diện `LoginWindow`, `RegisterWindow`, `MainWindow`, `ChatWindow`; biên tập video demo toàn nhóm và đăng tải YouTube |
| **6** | **Phạm Quốc Thuần** | Khung chat tương tác `ChatInteraction` (Reply, Forward, Emoji Picker); khởi tạo repository GitHub chung và lập phân công ban đầu |
