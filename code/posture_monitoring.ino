#include <WiFi.h>
#include "ThingSpeak.h"
#include <Wire.h>

// Your existing credentials
const char* ssid = "narzoN53";
const char* password = "0987654321";
unsigned long channelID = 3258201;
const char* writeAPIKey = "ZM6TX6RA8WN0HOO5";

#define BUZZER_PIN 2
WiFiClient client;

const float GOOD_POSTURE_MIN = 60.0;
const float GOOD_POSTURE_MAX = 87.0;
bool isSlouching = false;
unsigned long lastUpdate = 0;
const unsigned long UPDATE_INTERVAL = 15000;
unsigned long lastBuzzerBeep = 0;  // NEW: Buzzer timing
const unsigned long BUZZER_INTERVAL = 1500;  // 1 second

void setup() {
  Serial.begin(115200);
  Wire.begin(21, 22);
  pinMode(BUZZER_PIN, OUTPUT);
  
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500); Serial.print(".");
  }
  Serial.println("✅ WiFi Connected");
  
  Wire.beginTransmission(0x68);
  Wire.write(0x6B); Wire.write(0x00);
  Wire.endTransmission();
  Serial.println("✅ MPU6050 Ready | Continuous buzzer mode");
  
  ThingSpeak.begin(client);
}

void loop() {
  float pitch = getPitch();
  bool goodPosture = (pitch >= GOOD_POSTURE_MIN && pitch <= GOOD_POSTURE_MAX);
  
  // CONTINUOUS BUZZER LOGIC (NEW)
  if (!goodPosture) {
    // Bad posture: Buzz every 1 second
    if (millis() - lastBuzzerBeep > BUZZER_INTERVAL) {
      digitalWrite(BUZZER_PIN, HIGH);
      delay(200);  // Short buzz
      digitalWrite(BUZZER_PIN, LOW);
      Serial.println("🚨 BAD POSTURE! (Continuous alert)");
      lastBuzzerBeep = millis();
    }
  } else {
    // Good posture: Silence
    digitalWrite(BUZZER_PIN, LOW);
    if (isSlouching) {
      Serial.println("✅ Posture corrected!");
      isSlouching = false;
    }
  }
  
  isSlouching = !goodPosture;
  
  Serial.print("Pitch: "); Serial.print(pitch);
  Serial.print("° | Status: "); 
  Serial.println(goodPosture ? "GOOD (60-89°)" : "BAD (<60°) - BUZZING");
  
  // ThingSpeak
  if (millis() - lastUpdate > UPDATE_INTERVAL) {
    ThingSpeak.setField(1, pitch);
    ThingSpeak.setField(2, goodPosture ? 0 : 1);
    int x = ThingSpeak.writeFields(channelID, writeAPIKey);
    Serial.println(x == 200 ? "✅ ThingSpeak OK" : "❌ ThingSpeak FAIL");
    lastUpdate = millis();
  }
  
  delay(3000);  // Fast sensor reading
}

float getPitch() {
  Wire.beginTransmission(0x68);
  Wire.write(0x3B);
  Wire.endTransmission(false);
  Wire.requestFrom(0x68, 6);
  
  int16_t ax = Wire.read() << 8 | Wire.read();
  int16_t ay = Wire.read() << 8 | Wire.read();
  int16_t az = Wire.read() << 8 | Wire.read();
  
  float accelX = ax / 16384.0;
  float accelY = ay / 16384.0;
  float accelZ = az / 16384.0;
  
  return atan2(accelX, sqrt(accelY*accelY + accelZ*accelZ)) * 180 / PI;
}