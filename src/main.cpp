#include <Arduino.h>
#include <WiFi.h>
#include <Firebase_ESP_Client.h>

// WIFI
#define WIFI_SSID "SABRI KUPI 3"
#define WIFI_PASSWORD "tehdingin"

// FIREBASE
#define API_KEY "AIzaSyDS0-I-1KaMI18vMe6xasTNqOY38CKCyfA"
#define DATABASE_URL "https://monitoring-tanaman-cabai-68580-default-rtdb.asia-southeast1.firebasedatabase.app/"

// RELAY
#define RELAY_PIN 25

FirebaseData fbdo;
FirebaseAuth auth;
FirebaseConfig config;

String mode = "";
String pompa = "";

void setup() {
  Serial.begin(115200);

  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, HIGH); // OFF awal

  // WIFI
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.print("Connecting...");
  while (WiFi.status() != WL_CONNECTED) {
    Serial.print(".");
    delay(500);
  }
  Serial.println("Connected!");

  // FIREBASE
  config.api_key = API_KEY;
  config.database_url = DATABASE_URL;

  Firebase.begin(&config, &auth);
  Firebase.reconnectWiFi(true);
}

void loop() {

  // 🔥 BACA MODE
  if (Firebase.RTDB.getString(&fbdo, "/control/mode")) {
    mode = fbdo.stringData();
  }

  // 🔥 BACA POMPA
  if (Firebase.RTDB.getString(&fbdo, "/control/pompa")) {
    pompa = fbdo.stringData();
  }

  Serial.print("Mode: ");
  Serial.println(mode);

  Serial.print("Pompa: ");
  Serial.println(pompa);

  // 🔥 LOGIKA CONTROL
  if (mode == "MANUAL") {

    if (pompa == "ON") {
      digitalWrite(RELAY_PIN, LOW); // ON
      Serial.println("Pompa NYALA");
    } else {
      digitalWrite(RELAY_PIN, HIGH); // OFF
      Serial.println("Pompa MATI");
    }

  } else if (mode == "AUTO") {

    int soil;

    if (Firebase.RTDB.getInt(&fbdo, "/sensor/soil")) {
      soil = fbdo.intData();
    }

    Serial.print("Soil: ");
    Serial.println(soil);

    if (soil < 40) {
      digitalWrite(RELAY_PIN, LOW);
      Serial.println("AUTO: NYALA");
    } else {
      digitalWrite(RELAY_PIN, HIGH);
      Serial.println("AUTO: MATI");
    }
  }

  delay(3000);
}