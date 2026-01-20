#ifndef NETWORK_MANAGER_HPP
#define NETWORK_MANAGER_HPP

#include <WiFi.h>
#include <PubSubClient.h>
#include "Config.hpp" 

WiFiClient espClient;
PubSubClient client(espClient);

typedef void (*MsgCallback)(char*, uint8_t*, unsigned int);

// Biến timer cho việc reconnect
unsigned long lastReconnectAttempt = 0;

void setupNetwork(MsgCallback callback) {
    Serial.println("\n--- BAT DAU KET NOI (DIRECT HOTSPOT MODE) ---");
    
    // 1. Dọn dẹp & Chế độ Station
    WiFi.disconnect(true);
    delay(100);
    WiFi.mode(WIFI_STA);
    
    // Tắt chế độ tiết kiệm năng lượng để sóng khỏe nhất
    WiFi.setSleep(false);

    // 2. [QUAN TRỌNG] CẤU HÌNH IP TĨNH
    // Giúp ESP32 kết nối ngay lập tức mà không cần chờ DHCP cấp IP
    // Pi là 10.42.0.1 -> Ta đặt ESP32 là 10.42.0.50
    IPAddress local_IP(10, 42, 0, 50);
    IPAddress gateway(10, 42, 0, 1);
    IPAddress subnet(255, 255, 255, 0);

    if (!WiFi.config(local_IP, gateway, subnet)) {
        Serial.println("Loi cau hinh IP Tinh!");
    }

    // 3. Bắt đầu kết nối
    Serial.print(" Dang ket noi vao Hotspot: ");
    Serial.println(WIFI_SSID);

    // Kiểm tra nếu không có pass thì gửi NULL để báo hiệu Open Network
    if (String(WIFI_PASS) == "") {
        WiFi.begin(WIFI_SSID, NULL);
    } else {
        WiFi.begin(WIFI_SSID, WIFI_PASS);
    }

    // Chờ kết nối (Timeout 20s)
    int retries = 0;
    while (WiFi.status() != WL_CONNECTED && retries < 40) {
        delay(500);
        Serial.print(".");
        retries++;
    }

    // 4. Kiểm tra kết quả
    if (WiFi.status() == WL_CONNECTED) {
        Serial.println("\nKET NOI WIFI THANH CONG!");
        Serial.print("IP ESP32: ");
        Serial.println(WiFi.localIP());
        Serial.print("Gateway:  ");
        Serial.println(WiFi.gatewayIP());
        Serial.print("Signal:   ");
        Serial.println(WiFi.RSSI());
    } else {
        Serial.print("\nTHAT BAI. Status: ");
        Serial.println(WiFi.status());
    }

    // 5. Setup MQTT
    client.setServer(MQTT_SERVER, MQTT_PORT);
    client.setCallback(callback);
    // Tăng thời gian chờ mạng lên 1 chút cho ổn định
    client.setSocketTimeout(15);
    client.setKeepAlive(15);
}

// Hàm duy trì kết nối (Reconnect)
inline void maintainConnection() {
    if (!client.connected()) {
        long now = millis();
        // Chỉ thử lại mỗi 5 giây
        if (now - lastReconnectAttempt > 5000) {
            lastReconnectAttempt = now;
            
            // Nếu WiFi mất thì nối lại WiFi trước
            if (WiFi.status() != WL_CONNECTED) {
                Serial.println(" Mat Wifi. Dang ket noi lai...");
                // Logic kết nối lại đơn giản
                if (String(WIFI_PASS) == "") WiFi.begin(WIFI_SSID, NULL);
                else WiFi.begin(WIFI_SSID, WIFI_PASS);
                return;
            }

            // Thử nối MQTT
            String clientId = String(DEVICE_NODE_ID) + "_" + String(random(0xffff), HEX);
            Serial.print("Connecting to MQTT Broker (" + String(MQTT_SERVER) + ")... ");
            
            if (client.connect(clientId.c_str())) {
                Serial.println(" Broker Connected!");
                client.subscribe(TOPIC_CMD_LIVING);
                client.subscribe(TOPIC_CMD_ENTRANCE);   
                Serial.println(" Subscribed: " + String(TOPIC_CMD_LIVING));
                Serial.println(" Subscribed: " + String(TOPIC_CMD_ENTRANCE));
            } else {
                Serial.print(" Failed, rc=");
                Serial.println(client.state());
                // Mã lỗi -2 thường do sai IP Server hoặc Firewall trên Pi chặn Port 1883
            }
        }
    } else {
        client.loop(); 
    }
}

inline void sendMQTT(const char* topic, String jsonString) {
    if (client.connected()) {
        client.publish(topic, jsonString.c_str());
    }
}

#endif