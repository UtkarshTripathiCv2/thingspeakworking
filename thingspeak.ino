#include <WiFi.h>
#include <HTTPClient.h>

// WiFi credentials
const char* ssid = "jais";
const char* password = "Jackck333.";

// ThingSpeak API
String apiKey = "27463Q3OdfbdgrthrtgretgtesyshhhhhhhhhhhhhhhhhhhhhhhhhhhhhytkikkkkkkkkkkkkkkkkkkkkkI0";
const char* server = "http://api.thingspeak.com/update";

// Soil sensor pin
#define SOIL_PIN 34

void setup() {
  Serial.begin(115200);
  
  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nConnected!");
}

void loop() {
  int soilValue = analogRead(SOIL_PIN);

  Serial.print("Soil Moisture: ");
  Serial.println(soilValue);

  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;

    String url = String(server) + "?api_key=" + apiKey + "&field1=" + String(soilValue);

    http.begin(url);
    int httpResponseCode = http.GET();

    Serial.print("HTTP Response: ");
    Serial.println(httpResponseCode);

    http.end();
  }

  delay(15000); // ThingSpeak needs 15 sec delay
}
