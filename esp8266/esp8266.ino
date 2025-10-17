#include <ESP8266WiFi.h>
#include <ESP8266HTTPClient.h>
#include <ArduinoJson.h>
#include <Hash.h>  // untuk HMAC-SHA256

// Konfigurasi Wi-Fi
const char* ssid = "SSID_WIFI";
const char* password = "PASSWORD_WIFI";

// Konfigurasi server
const char* serverURL = "http://yourserver:8080/api/v1/attendance";
const char* deviceID = "ESP01";
const char* secretKey = "super_secret_change_me";  // harus sama di DB

void setup() {
  Serial.begin(115200);  // debug
  Serial1.begin(9600);   // serial dari Mega

  WiFi.begin(ssid, password);
  Serial.print("Connecting WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi connected!");
}

void loop() {
  if (Serial1.available()) {
    String jsonStr = Serial1.readStringUntil('\n');
    Serial.println("Received from Mega: " + jsonStr);

    // Hitung HMAC-SHA256
    String signature = hmacSha256(jsonStr, secretKey);

    // Kirim POST ke server
    if (WiFi.status() == WL_CONNECTED) {
      HTTPClient http;
      http.begin(serverURL);
      http.addHeader("Content-Type", "application/json");
      http.addHeader("X-Device-ID", deviceID);
      http.addHeader("X-Signature", signature);

      int httpResponseCode = http.POST(jsonStr);
      String payload = http.getString();

      Serial.print("HTTP Response: "); Serial.println(httpResponseCode);
      Serial.println("Server response: " + payload);

      http.end();
    }
  }
}

String hmacSha256(String message, String key) {
  // Gunakan library Hash atau crypto untuk ESP8266
  // Contoh stub (implementasi bisa pakai Crypto library)
  return key; // stub, harus diganti implementasi HMAC-SHA256
}
