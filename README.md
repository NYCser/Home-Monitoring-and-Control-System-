# Home-Monitoring-and-Control-System-

Dự án thiết kế và triển khai hệ thống nhà thông minh dựa trên mô hình kiến trúc Hybrid kết hợp giữa mạng cục bộ (Master-Slave) và điện toán đám mây (Cloud). Hệ thống cho phép giám sát môi trường và điều khiển thiết bị gia dụng theo thời gian thực với độ trễ thấp và tính bảo mật cao.

link youtube :  https://youtu.be/3avgZWzyWSM

link báo cáo : https://drive.google.com/file/d/12MzW__O_mpjKj-cyMSKPOkyj4wc5ZLt3/view?usp=sharing

link web : http://127.0.0.1:5500/NhaThongMinh-Web/index.html

<img width="1637" height="858" alt="image" src="https://github.com/user-attachments/assets/e33b3642-9a99-4f20-bb7e-7231c8bc4aac" />

### Tính năng nổi bật

- Mô hình Hybrid linh hoạt: Kết hợp Raspberry Pi làm Gateway trung tâm và các node ESP32 phân tán.
- Chế độ Offline-first: Đảm bảo hệ thống vẫn vận hành bình thường trong mạng LAN ngay cả khi mất kết nối Internet.
- Xác thực đa yếu tố: Kiểm soát ra vào bằng thẻ từ RFID và cảm biến vân tay sinh trắc học.
- Giám sát môi trường đa điểm: Theo dõi nhiệt độ, độ ẩm (DHT11), chất lượng không khí (CO2, TVOC từ CCS811) và cảnh báo rò rỉ gas/lửa (MQ-2).
- Điều khiển đa nền tảng: Giao diện điều khiển đồng nhất trên cả Web Dashboard và Mobile App (Android/iOS) thông qua Capacitor.
- Tự động hóa thông minh: Lập lịch điều khiển thiết bị hoặc tự động phản ứng theo ngưỡng cảm biến (ví dụ: bật quạt khi trời nóng hoặc cảnh báo khi rò rỉ gas).

### Công nghệ sử dụng

- Phần cứng: Raspberry Pi 4 (Master), ESP32 (Slave), RFID RC522, AS608 Fingerprint, DHT11, CCS811, MQ-2.
- Giao thức truyền thông: MQTT (Mosquitto Broker), HTTP/RESTful API, WebSocket.
- Backend & Cloud: Python (Gateway Logic), Google Firebase (Firestore), MongoDB.
- Frontend: HTML5, CSS3, JavaScript , Capacitor.
- DevOps: Docker (Containerization).

### Kiến trúc hệ thống
Hệ thống được chia thành 3 lớp chính:

     Device Layer: Các node ESP32 tại các phòng (Phòng khách, Phòng ngủ, Phòng bếp) thu thập dữ liệu và điều khiển thiết bị.

    Gateway Layer (Master): Raspberry Pi đóng vai trò trung tâm điều phối, chạy MQTT Broker và xử lý logic cục bộ.

    Cloud Layer: Firebase Firestore lưu trữ dữ liệu thời gian thực và đồng bộ hóa với người dùng.

📂 Cấu trúc dự án

├── firmware/              # Mã nguồn cho các node ESP32 (C++/Arduino)

│   ├── living_room/       # Node phòng khách (Xác thực vân tay, RFID)

│   ├── bed_room/          # Node phòng ngủ (Chất lượng không khí)

│   └── kitchen/           # Node phòng bếp (Cảnh báo an toàn)

├── gateway/               # Logic điều phối trên Raspberry Pi (Python)

├── web-app/               # Giao diện quản lý (HTML/CSS/JS)

└── mobile-app/            # App Android/iOS (Capacitor)

### Hướng dẫn cài đặt nhanh

- Cấu hình Raspberry Pi (Gateway)
- Cài đặt Docker và Docker Compose.

Chạy Mosquitto Broker và MongoDB bằng Docker.

Cài đặt các thư viện Python cần thiết: paho-mqtt, firebase-admin, pymongo.

- Nạp Firmware cho ESP32
- Sử dụng PlatformIO hoặc Arduino IDE.

Cấu hình thông tin WiFi và địa chỉ MQTT Broker (IP của Raspberry Pi) trong file code.

- Thiết lập Firebase
- Tạo dự án trên Firebase Console.

Tải file serviceAccountKey.json và đặt vào thư mục gateway/ để xác thực.

Thành viên thực hiện
Dự án được thực hiện bởi nhóm HYV - HCMUTE:

Phan Hoàng Hạc

Cao Như Ý

Hồ Bảo Việt

Dự án này là báo cáo cuối kỳ cho học phần Thực tập Kiến trúc và Giao thức IoT.
