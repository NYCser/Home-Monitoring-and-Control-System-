#include <Arduino.h>
#include "Config.hpp"           
#include "NetworkManager.hpp"   
#include "HardwareControl.hpp"  

int lastBtnFanState = HIGH;
int lastBtnLightState = HIGH;
unsigned long lastDebounceTime = 0;
const unsigned long debounceDelay = 200; // 200ms chống rung

// Callback khi nhận tin nhắn MQTT
void mqttCallback(char* topic, byte* payload, unsigned int length) {
    String message;
    for (unsigned int i = 0; i < length; i++) {
        message += (char)payload[i];
    }
    // Chuyển việc xử lý sang HardwareControl
    processCommand(String(topic), message);
}

void setup() {
    Serial.begin(115200);
    delay(1000); 
    
    // 1. Setup Phần cứng (Sensors, Pins)
    setupHardware(); 
    // 2. Setup Mạng (Kết nối Wifi, MQTT ban đầu)
    setupNetwork(mqttCallback); 
    
    Serial.println(">>> LIVINGROOM NODE READY <<<");
}

void loop() {
    // 1. Duy trì kết nối (Non-blocking)
    maintainConnection();

    // 2. Chạy logic đọc cảm biến và gửi dữ liệu
    loopHardware();
}