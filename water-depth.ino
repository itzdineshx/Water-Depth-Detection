#include <ESP8266WiFi.h>
#include <WiFiClientSecure.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>
#include <Servo.h>

// ================= WIFI =================
const char* WIFI_SSID = "zoro5g";
const char* WIFI_PASSWORD = "098098098";

// ================= MQTT =================
const char* MQTT_HOST = "e5c35c674acb4ec6bdb8514fa465cfa6.s1.eu.hivemq.cloud";
const uint16_t MQTT_PORT = 8883;

const char* MQTT_USER = "Zayma";
const char* MQTT_PASSWORD = "Reddragon123";

const char* TOPIC_CONTROL = "zara/home/control";
const char* TOPIC_STATUS = "zara/home/status";

// TLS
const bool MQTT_USE_TLS = true;

// ================= PINS =================
// NodeMCU Pins

#define PIN_LIGHT D1
#define PIN_FAN D2
#define PIN_AC D5
#define PIN_TV D6

#define PIN_CURTAIN_SERVO D7
#define PIN_DOOR_SERVO D8

// ================= SERVO =================
Servo curtainServo;
Servo doorServo;

const int CURTAIN_OPEN_ANGLE = 170;
const int CURTAIN_CLOSE_ANGLE = 10;

const int DOOR_LOCK_ANGLE = 170;
const int DOOR_UNLOCK_ANGLE = 10;

// ================= MQTT =================
WiFiClient wifiClient;
WiFiClientSecure secureClient;
PubSubClient mqttClient;

// ================= STATES =================
bool lightOn = false;
bool fanOn = false;
bool acOn = false;
bool tvOn = false;

bool curtainsOpen = false;
bool doorLocked = true;

int fanLevel = 0;
int acLevel = 0;
int acTempC = 24;

// =====================================================

void applyOutputs() {

  digitalWrite(PIN_LIGHT, lightOn ? HIGH : LOW);
  digitalWrite(PIN_TV, tvOn ? HIGH : LOW);

  // PWM
  analogWrite(PIN_FAN, fanOn ? fanLevel : 0);
  analogWrite(PIN_AC, acOn ? acLevel : 0);

  curtainServo.write(
    curtainsOpen ?
    CURTAIN_OPEN_ANGLE :
    CURTAIN_CLOSE_ANGLE
  );

  doorServo.write(
    doorLocked ?
    DOOR_LOCK_ANGLE :
    DOOR_UNLOCK_ANGLE
  );
}

// =====================================================

void publishStatus(String status) {

  StaticJsonDocument<512> doc;

  doc["status"] = status;

  doc["light_on"] = lightOn;
  doc["fan_on"] = fanOn;
  doc["fan_level"] = fanLevel;

  doc["ac_on"] = acOn;
  doc["ac_level"] = acLevel;
  doc["ac_temp_c"] = acTempC;

  doc["tv_on"] = tvOn;

  doc["curtains_open"] = curtainsOpen;
  doc["door_locked"] = doorLocked;

  char payload[512];

  serializeJson(doc, payload);

  mqttClient.publish(TOPIC_STATUS, payload);
}

// =====================================================

void applyAction(String action, int value) {

  action.toLowerCase();

  // LIGHT
  if (action == "light_on") {
    lightOn = true;
  }

  else if (action == "light_off") {
    lightOn = false;
  }

  // FAN
  else if (action == "fan_on") {

    fanOn = true;

    if (value > 0) {
      fanLevel = value;
    }

    if (fanLevel == 0) {
      fanLevel = 700;
    }
  }

  else if (action == "fan_off") {
    fanOn = false;
    fanLevel = 0;
  }

  // AC
  else if (action == "ac_on") {

    acOn = true;

    if (value > 0) {
      acLevel = value;
    }

    if (acLevel == 0) {
      acLevel = 700;
    }
  }

  else if (action == "ac_off") {
    acOn = false;
    acLevel = 0;
  }

  // TV
  else if (action == "tv_on") {
    tvOn = true;
  }

  else if (action == "tv_off") {
    tvOn = false;
  }

  // CURTAIN
  else if (action == "curtain_open") {
    curtainsOpen = true;
  }

  else if (action == "curtain_close") {
    curtainsOpen = false;
  }

  // DOOR
  else if (action == "door_lock") {
    doorLocked = true;
  }

  else if (action == "door_unlock") {
    doorLocked = false;
  }

  // ALL ON
  else if (action == "all_on") {

    lightOn = true;
    fanOn = true;
    acOn = true;
    tvOn = true;

    curtainsOpen = true;
    doorLocked = false;

    fanLevel = 700;
    acLevel = 700;
  }

  // ALL OFF
  else if (action == "all_off") {

    lightOn = false;
    fanOn = false;
    acOn = false;
    tvOn = false;

    curtainsOpen = false;
    doorLocked = true;

    fanLevel = 0;
    acLevel = 0;
  }

  applyOutputs();

  publishStatus(action);
}

// =====================================================

void mqttCallback(char* topic, byte* payload, unsigned int length) {

  StaticJsonDocument<256> doc;

  DeserializationError error =
    deserializeJson(doc, payload, length);

  if (error) {
    return;
  }

  String action = doc["action"] | "";
  int value = doc["value"] | -1;

  Serial.println(action);

  applyAction(action, value);
}

// =====================================================

void connectWiFi() {

  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  Serial.print("Connecting WiFi");

  while (WiFi.status() != WL_CONNECTED) {

    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("WiFi Connected");
}

// =====================================================

void connectMQTT() {

  while (!mqttClient.connected()) {

    Serial.print("Connecting MQTT...");

    String clientId =
      "NodeMCU-" + String(ESP.getChipId());

    bool status;

    if (MQTT_USE_TLS) {

      secureClient.setInsecure();

      status =
        mqttClient.connect(
          clientId.c_str(),
          MQTT_USER,
          MQTT_PASSWORD
        );
    }

    else {

      status =
        mqttClient.connect(
          clientId.c_str(),
          MQTT_USER,
          MQTT_PASSWORD
        );
    }

    if (status) {

      Serial.println("Connected");

      mqttClient.subscribe(TOPIC_CONTROL);

      publishStatus("online");
    }

    else {

      Serial.print("Failed: ");
      Serial.println(mqttClient.state());

      delay(3000);
    }
  }
}

// =====================================================

void setup() {

  Serial.begin(115200);

  pinMode(PIN_LIGHT, OUTPUT);
  pinMode(PIN_TV, OUTPUT);

  pinMode(PIN_FAN, OUTPUT);
  pinMode(PIN_AC, OUTPUT);

  analogWriteRange(1023);

  curtainServo.attach(PIN_CURTAIN_SERVO);
  doorServo.attach(PIN_DOOR_SERVO);

  applyOutputs();

  connectWiFi();

  if (MQTT_USE_TLS) {

    secureClient.setInsecure();

    mqttClient.setClient(secureClient);
  }

  else {

    mqttClient.setClient(wifiClient);
  }

  mqttClient.setServer(MQTT_HOST, MQTT_PORT);

  mqttClient.setCallback(mqttCallback);
}

// =====================================================

void loop() {

  if (!mqttClient.connected()) {
    connectMQTT();
  }

  mqttClient.loop();
}