#include <Arduino.h>
#include <WiFi.h>
#include <esp_now.h>
#include <esp_wifi.h>
#include <esp_now_manager.hpp>
#include <packets.h>

// Create a struct_message called myData
struct_message myData;

// callback function that will be executed when data is received
void OnDataRecv(const uint8_t * mac, const uint8_t *incomingData, int len) {
    Serial.println("Reading packet");
    memcpy(&myData, incomingData, sizeof(myData));
    Serial.print("Bytes received: ");
    Serial.println(len);
    Serial.println("silent_trigger: " + String(myData.silent_trigger));
    Serial.println("battery_level: " + String(myData.battery_level));
    Serial.println("mac_address: " + String(myData.mac_address) + "\n");
}
 
void setup() {
    // Initialize Serial Monitor
    Serial.begin(115200);
    delay(3000);

    // Set device as a Wi-Fi Station
    WiFi.mode(WIFI_STA);

    esp_now_man.begin(false, 6, OnDataRecv, nullptr);
    esp_now_man.read_mac_address();
}
 
void loop() {
    delay(100);
}