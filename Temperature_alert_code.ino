#define BLYNK_TEMPLATE_ID "TMPL3wRiJcf9y"

#define BLYNK_TEMPLATE_NAME "Temperature Alert"

#define BLYNK_AUTH_TOKEN "gkZIjHMpdMJyTilJcpqxbQ6Aw_O7mbRZ"

#include <WiFi.h>

#include <BlynkSimpleEsp32.h>

#include <DHT.h>

#define DHTPIN 15 

#define DHTTYPE DHT11 

DHT dht(DHTPIN, DHTTYPE);

BlynkTimer timer;

char auth[] = BLYNK_AUTH_TOKEN;

char ssid[] = "Samsung"; 

char pass[] = "sathvika"; 

float temperature;

float humidity;

void sendSensor() {

humidity = dht.readHumidity();

temperature = dht.readTemperature();

if (isnan(temperature) || isnan(humidity)) {

Serial.println("Failed to read from DHT sensor!");

return;

}

Serial.print("Temperature: ");

Serial.print(temperature);

Serial.print(" °C | Humidity: ");

Serial.print(humidity);

Serial.println(" %");

// Send data to Blynk app

Blynk.virtualWrite(V5, temperature);

Blynk.virtualWrite(V6, humidity);

// Alert condition

if (temperature > 30) {

Blynk.logEvent("temp_alert", String("High Temperature: ") + temperature + "°C");

}

}
void setup() {

Serial.begin(115200);

Blynk.begin(auth, ssid, pass);

dht.begin();

timer.setInterval(2000L, sendSensor); // send data every 2 seconds

}

void loop() {

// Check WiFi connection

if (WiFi.status() != WL_CONNECTED) {

Serial.println("WiFi lost. Reconnecting...");

WiFi.begin(ssid, pass);

while (WiFi.status() != WL_CONNECTED) {

delay(500);

Serial.print(".");

}

Serial.println();

Serial.print("WiFi reconnected! IP: ");

Serial.println(WiFi.localIP());

}

Blynk.run();

timer.run();

}
