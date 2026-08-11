# ⛅ Weather Station (Trạm Thời Tiết )

## 1. Giới thiệu dự án
Dự án trạm thời tiết thông minh sử dụng vi điều khiển **ESP32**, kết hợp cảm biến **DHT11** để đo nhiệt độ và độ ẩm không khí thực tế. Hệ thống tích hợp màn hình **OLED** hiển thị trực quan thông tin cùng hiệu ứng chữ chạy dự báo thời tiết, đồng thời kết nối với nền tảng IoT **Blynk** để giám sát từ xa và gửi cảnh báo khi điều kiện thời tiết vượt ngưỡng.


## 2. Các tính năng chính
* 🌡️ **Đo môi trường thời gian thực:** Cập nhật nhiệt độ và độ ẩm không khí liên tục qua cảm biến DHT11.
* ☁️ **Dự báo thời tiết thông minh:** Tự động phân tích dữ liệu nhiệt độ và độ ẩm để đưa ra các trạng thái dự báo (Trời nắng, Nhiều mây, Có thể mưa, Ổn định...).
* 📺 **Hiển thị trực quan:** Giao diện sắc nét trên màn hình OLED 128x64 kèm dòng chữ chạy marquee thông báo trạng thái.
* 📱 **Giám sát & Cảnh báo IoT:** Gửi thông số lên Blynk Dashboard và tự động kích hoạt sự kiện cảnh báo (`Blynk.logEvent`) khi thời tiết khắc nghiệt.


## 3. Sơ đồ kết nối phần cứng (Pin Mapping)

| Linh kiện | Chân trên ESP32 |
| :--- | :--- |
| **DHT11** (Chân Data) | GPIO 27 |
| **Màn hình OLED (SDA)** | GPIO 21 |
| **Màn hình OLED (SCL)** | GPIO 22 |
| **Nguồn (VCC / GND)** | 3.3V hoặc 5V / GND |


## 4. Hướng dẫn cài đặt và sử dụng
1. Mở file mã nguồn bằng **Arduino IDE**.
2. Cài đặt các thư viện cần thiết qua Library Manager: 
   * `Blynk`
   * `Adafruit GFX Library`
   * `Adafruit SSD1306`
   * `DHT sensor library`
3. Điền thông tin WiFi của bạn (`ssid`, `pass`) và Blynk Auth Token vào các dòng đầu tiên của code.
4. Chọn đúng Board **ESP32 Dev Module**, chọn cổng COM tương ứng và nhấn **Upload** để nạp code lên mạch.
