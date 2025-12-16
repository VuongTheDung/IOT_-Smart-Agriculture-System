#include <WiFi.h>
#include <PubSubClient.h>
#include <DHT.h>
#include <Wire.h>
#include <BH1750.h>
#include <ArduinoJson.h>

#define DHTPIN 4
#define DHTTYPE DHT11

// WiFi info
const char* ssid = "Dũng";
const char* password = "12345678";

// Mosquitto
const char* mosq_server = "172.20.10.2";
const int mosq_port = 1883;

// ThingsBoard Cloud
const char* tb_server = "mqtt.thingsboard.cloud";
const int tb_port = 1883;
const char* tb_token = "6GN5Fbv4rbAG8jPVY1vj";  

// WiFiClients riêng biệt
WiFiClient mosqWifiClient;
WiFiClient tbWifiClient;

PubSubClient mosqClient(mosqWifiClient);
PubSubClient tbClient(tbWifiClient);

DHT dht(DHTPIN, DHTTYPE);
BH1750 lightMeter;

void setup_wifi() {
  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi connected!");
}

void reconnectMosq() {
  if (!mosqClient.connected()) {
    if (mosqClient.connect("ESP32_SENSOR_MOSQ")) {
      Serial.println("Connected to Mosquitto broker.");
    } else {
      Serial.print("Mosquitto connect failed, rc=");
      Serial.println(mosqClient.state());
    }
  }
}

void reconnectThingsBoard() {
  if (!tbClient.connected()) {
    if (tbClient.connect("ESP32_SENSOR_TB", tb_token, NULL)) {
      Serial.println("Connected to ThingsBoard.");
    } else {
      Serial.print("ThingsBoard connect failed, rc=");
      Serial.println(tbClient.state());
    }
  }
}

void setup() {
  Serial.begin(115200);
  setup_wifi();

  dht.begin();
  Wire.begin();
  lightMeter.begin();

  mosqClient.setServer(mosq_server, mosq_port);
  tbClient.setServer(tb_server, tb_port);
}

void loop() {
  reconnectMosq();
  reconnectThingsBoard();

  mosqClient.loop();
  tbClient.loop();

  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();
  float lux = lightMeter.readLightLevel();

  Serial.printf("Temperature: %.2f °C | Humidity: %.2f %% | Light: %.2f lux\n", temperature, humidity, lux);

  // Chuẩn bị JSON payload
  StaticJsonDocument<256> doc;
  doc["temperature"] = temperature;
  doc["humidity"] = humidity;
  doc["light"] = lux;

  char payload[256];
  serializeJson(doc, payload);

  // Gửi tới Mosquitto (cho ESP32_CONTROL)
  mosqClient.publish("home/sensor/data", payload);

  // Gửi tới ThingsBoard Cloud
  tbClient.publish("v1/devices/me/telemetry", payload);

  delay(5000);
}
