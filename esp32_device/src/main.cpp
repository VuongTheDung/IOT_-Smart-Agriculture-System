#include <WiFi.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>

#define FAN_PIN 19
#define LED_PIN 18

const char* ssid = "Dũng";
const char* password = "12345678";

// ThingsBoard
const char* tb_server = "mqtt.thingsboard.cloud";
const int tb_port = 1883;
const char* tb_token = "wuGKEv9cEVOmhhWLZopG";  // Device token từ ThingsBoard

// Mosquitto local
const char* mosq_server = "172.20.10.2";
const int mosq_port = 1883;

// Tách 2 WiFiClient
WiFiClient mosqWifiClient;
WiFiClient tbWifiClient;

PubSubClient mosqClient(mosqWifiClient);
PubSubClient tbClient(tbWifiClient);

bool manualFan = false, manualLight = false;
unsigned long fanResetTime = 0, lightResetTime = 0;

void setup_wifi() {
  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi connected!");
}

void handleSensorData(char* topic, byte* payload, unsigned int length) {
  StaticJsonDocument<128> doc;
  if (deserializeJson(doc, payload, length)) return;

  float temperature = doc["temperature"];
  float light = doc["light"];

  Serial.printf("Received MQTT -> Temp: %.2f °C | Light: %.2f lux\n", temperature, light);

  // Điều kiện quạt: bật khi nhiệt độ > 30°C
  if (!manualFan) {
    if (temperature > 30) {
      digitalWrite(FAN_PIN, HIGH); // bật quạt
      Serial.println("Fan ON (Temp > 30°C)");
    } else {
      digitalWrite(FAN_PIN, LOW);  // tắt quạt
      Serial.println("Fan OFF (Temp <= 30°C)");
    }
  }

  // Điều kiện đèn: bật khi ánh sáng < 100 lux
  if (!manualLight) {
    if (light < 100) {
      digitalWrite(LED_PIN, HIGH); // bật đèn
      Serial.println("Light ON (Lux < 100)");
    } else {
      digitalWrite(LED_PIN, LOW);  // tắt đèn
      Serial.println("Light OFF (Lux >= 100)");
    }
  }
}

void handleRPC(char* topic, byte* payload, unsigned int length) {
  StaticJsonDocument<128> doc;
  deserializeJson(doc, payload, length);

  String method = doc["method"];
  bool params = doc["params"];

  if (method == "setFan") {
    manualFan = true;
    digitalWrite(FAN_PIN, params ? HIGH : LOW);
    Serial.printf("RPC Fan: %s\n", params ? "ON" : "OFF");
    if (!params) fanResetTime = millis() + 30000;
  }

  if (method == "setLight") {
    manualLight = true;
    digitalWrite(LED_PIN, params ? HIGH : LOW);
    Serial.printf("RPC Light: %s\n", params ? "ON" : "OFF");
    if (!params) lightResetTime = millis() + 30000;
  }
}

void reconnect() {
  if (!mosqClient.connected()) {
    if (mosqClient.connect("ESP32_CONTROL_MOSQ")) {
      mosqClient.subscribe("home/sensor/data");
      Serial.println("Connected to Mosquitto.");
    } else {
      Serial.printf("Mosquitto failed, rc=%d\n", mosqClient.state());
    }
  }

  if (!tbClient.connected()) {
    if (tbClient.connect("ESP32_CONTROL_TB", tb_token, NULL)) {
      tbClient.subscribe("v1/devices/me/rpc/request/+");
      Serial.println("Connected to ThingsBoard.");
    } else {
      Serial.printf("ThingsBoard failed, rc=%d\n", tbClient.state());
    }
  }
}

void setup() {
  Serial.begin(115200);
  setup_wifi();

  mosqClient.setServer(mosq_server, mosq_port);
  tbClient.setServer(tb_server, tb_port);

  mosqClient.setCallback(handleSensorData);
  tbClient.setCallback(handleRPC);

  pinMode(FAN_PIN, OUTPUT);
  pinMode(LED_PIN, OUTPUT);

  digitalWrite(FAN_PIN, LOW);  // Khởi tạo tắt
  digitalWrite(LED_PIN, LOW);

  Serial.println("Initial state: Fan OFF | Light OFF");
}

void loop() {
  reconnect();
  mosqClient.loop();
  tbClient.loop();

  if (manualFan && fanResetTime > 0 && millis() > fanResetTime) {
    manualFan = false;
    fanResetTime = 0;
    Serial.println("Fan auto mode restored.");
  }

  if (manualLight && lightResetTime > 0 && millis() > lightResetTime) {
    manualLight = false;
    lightResetTime = 0;
    Serial.println("Light auto mode restored.");
  }
}
