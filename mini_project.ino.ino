#include <ESP8266WiFi.h>
#include <Firebase_ESP_Client.h>
#include <addons/TokenHelper.h>

// ==========================================
// 1. WIFI CONFIGURATION
// ==========================================

#define WIFI_SSID "404 Error : Connection lost"
#define WIFI_PASSWORD "12345678"

// ==========================================
// 2. FIREBASE CONFIGURATION
// ==========================================

#define API_KEY "AIzaSyBA_vMXVHsE-qB51D8osrv0piMnGGFo_cI"

#define DATABASE_URL "https://home-automation-faba1-default-rtdb.firebaseio.com/"

#define USER_EMAIL "haswanthkodali88@gmail.com"
#define USER_PASSWORD "#HASWANTH#"

// ==========================================
// 3. RELAY GPIO CONFIGURATION
// ==========================================

#define RELAY1 5      // GPIO5 - LED BULB 1
#define RELAY2 4      // GPIO4 - LED BULB 2
#define RELAY3 14     // GPIO14 - BUZZER 1
#define RELAY4 12     // GPIO12 - BUZZER 2

// ==========================================
// 4. RELAY TRIGGER CONFIGURATION
// ==========================================

// Active-HIGH relay:
#define RELAY_ON LOW
#define RELAY_OFF HIGH

// For active-LOW relay modules, use:
// #define RELAY_ON LOW
// #define RELAY_OFF HIGH

// ==========================================
// 5. FIREBASE OBJECTS
// ==========================================

FirebaseData fbdo;
FirebaseAuth auth;
FirebaseConfig config;

// Firebase database paths
String relayPaths[4] = {
  "/home/relay1",
  "/home/relay2",
  "/home/relay3",
  "/home/relay4"
};

// Relay GPIO pins
int relayPins[4] = {
  RELAY1,
  RELAY2,
  RELAY3,
  RELAY4
};

// Appliance names
String loadNames[4] = {
  "LED BULB 1",
  "LED BULB 2",
  "BUZZER 1",
  "BUZZER 2"
};

// ==========================================
// 6. TIMING CONFIGURATION
// ==========================================

unsigned long previousMillis = 0;
const unsigned long interval = 1000;

// ==========================================
// 7. SETUP
// ==========================================

void setup() {

  Serial.begin(115200);
  delay(500);

  Serial.println();
  Serial.println("================================");
  Serial.println(" ESP8266 SMART HOME AUTOMATION");
  Serial.println(" FOUR LOAD CONTROL SYSTEM");
  Serial.println("================================");

  // Initialize all relays OFF
  for (int i = 0; i < 4; i++) {
    digitalWrite(relayPins[i], RELAY_OFF);
    pinMode(relayPins[i], OUTPUT);
  }

  // Connect to WiFi
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  Serial.print("Connecting to WiFi");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("WiFi Connected!");

  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());

  // Firebase configuration
  config.api_key = API_KEY;
  config.database_url = DATABASE_URL;

  // Firebase email/password authentication
  auth.user.email = USER_EMAIL;
  auth.user.password = USER_PASSWORD;

  config.token_status_callback = tokenStatusCallback;

  Firebase.begin(&config, &auth);
  Firebase.reconnectWiFi(true);

  Serial.println("Firebase Initialized!");
  Serial.println("Waiting for Firebase commands...");
}

// ==========================================
// 8. MAIN LOOP
// ==========================================

void loop() {

  // WiFi disconnection protection
  if (WiFi.status() != WL_CONNECTED) {

    for (int i = 0; i < 4; i++) {
      digitalWrite(relayPins[i], RELAY_OFF);
    }

    return;
  }

  // Read Firebase every 1 second
  if (Firebase.ready() &&
      millis() - previousMillis >= interval) {

    previousMillis = millis();

    for (int i = 0; i < 4; i++) {

      if (Firebase.RTDB.getBool(
            &fbdo,
            relayPaths[i].c_str())) {

        bool relayState = fbdo.boolData();

        // Control relay
        digitalWrite(
          relayPins[i],
          relayState ? RELAY_ON : RELAY_OFF
        );

        Serial.print(loadNames[i]);
        Serial.print(" : ");

        Serial.println(
          relayState ? "ON" : "OFF"
        );

      } else {

        Serial.print("Firebase read failed: ");
        Serial.println(loadNames[i]);

        Serial.println(fbdo.errorReason());
      }
    }

    Serial.println("------------------------------");
  }

}