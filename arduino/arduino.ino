#include <Adafruit_Fingerprint.h>
#include <SoftwareSerial.h>
#include <ArduinoJson.h>

// Serial untuk debugging
#define DEBUG_SERIAL Serial

// Fingerprint sensor via hardware serial (Mega memiliki Serial1, Serial2, Serial3)
#define FINGERPRINT_SERIAL Serial1
Adafruit_Fingerprint finger = Adafruit_Fingerprint(&FINGERPRINT_SERIAL);

// Data user terakhir untuk deteksi IN/OUT
int lastUserID = -1;

void setup() {
  DEBUG_SERIAL.begin(9600);
  FINGERPRINT_SERIAL.begin(57600);

  DEBUG_SERIAL.println("Initializing fingerprint sensor...");
  if (finger.begin()) {
    DEBUG_SERIAL.println("Fingerprint sensor ready!");
  } else {
    DEBUG_SERIAL.println("Sensor not found");
    while (1) delay(1);
  }
}

void loop() {
  getFingerprintID();
  delay(500);
}

uint8_t getFingerprintID() {
  uint8_t p = finger.getImage();
  if (p != FINGERPRINT_OK) return p;

  p = finger.image2Tz();
  if (p != FINGERPRINT_OK) return p;

  p = finger.fingerFastSearch();
  if (p != FINGERPRINT_OK) return p;

  int id = finger.fingerID;
  int confidence = finger.confidence;

  DEBUG_SERIAL.print("Found ID #"); DEBUG_SERIAL.print(id);
  DEBUG_SERIAL.print(" with confidence "); DEBUG_SERIAL.println(confidence);

  // Tentukan status IN/OUT
  String status = "IN";
  if (lastUserID == id) {
    status = "OUT";
    lastUserID = -1;  // reset
  } else {
    lastUserID = id;
  }

  // Buat JSON data
  StaticJsonDocument<200> doc;
  doc["fingerprint_id"] = id;
  doc["status"] = status;
  doc["timestamp"] = millis(); // bisa diganti RTC jika ada
  doc["client_event_id"] = String(millis()); // untuk unique ID

  char buffer[256];
  serializeJson(doc, buffer);

  // Kirim ke ESP8266 via Serial2
  Serial2.println(buffer);

  return id;
}
