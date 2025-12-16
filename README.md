💡🌬️ Smart Fan & Light IoT System
📌 Giới thiệu

Dự án Smart Fan & Light IoT System là hệ thống IoT giám sát và điều khiển quạt và đèn thông minh thông qua nền tảng ThingsBoard. Hệ thống thu thập dữ liệu môi trường từ DHT11 (nhiệt độ, độ ẩm) và BH1750 (ánh sáng), hiển thị dữ liệu thời gian thực trên dashboard web, đồng thời hỗ trợ tự động hóa, cảnh báo và dự báo thời tiết bằng AI.

🚀 Tính năng chính
🔍 Giám sát & thu thập dữ liệu

Đọc dữ liệu từ cảm biến DHT11 và BH1750.

Gửi dữ liệu lên ThingsBoard qua MQTT.

Hiển thị biểu đồ nhiệt độ, độ ẩm, ánh sáng theo thời gian thực.

🎛️ Điều khiển thiết bị từ xa

Điều khiển bật/tắt quạt và đèn qua dashboard ThingsBoard.

Hỗ trợ chế độ tự động và thủ công.

🤖 Tự động hóa thông minh

Tự động bật đèn khi ánh sáng < 100 Lux.

Tự động bật quạt khi nhiệt độ > 30°C.

🚨 Cảnh báo

Cảnh báo khi nhiệt độ hoặc ánh sáng vượt ngưỡng.

Hiển thị trạng thái cảnh báo trực tiếp trên dashboard.

📊 Dashboard 

Dashboard giám sát thiết bị và cảm biến.

Dashboard dự báo thời tiết sử dụng Random Forest Regressor.

🛠️ Công nghệ sử dụng

Phần cứng: ESP32, DHT11, BH1750, Relay, Quạt, LED

Nền tảng: ThingsBoard, MQTT

AI: Python, Random Forest Regressor

HÌNH ẢNH MINH HOẠ

Dashboard giám sát

<img width="1740" height="930" alt="image" src="https://github.com/user-attachments/assets/2e8a359a-8b3f-4424-9093-e974a8146e50" />

Dashboard dự đoán xu hướng môi trường

<img width="1323" height="713" alt="image" src="https://github.com/user-attachments/assets/47942250-4be9-4b41-b175-64abe9e1fd7d" />

