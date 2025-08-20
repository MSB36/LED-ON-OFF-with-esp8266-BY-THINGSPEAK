#include <ESP8266WiFi.h>
#include <WiFiClientSecure.h>
#include <ESP8266HTTPClient.h>

const char* ssid = "Narkutha";
const char* password = "123556789";

const int LED = D5;

String talkBackID = "55167";
String apiKey = "YK1OUDGZ2AXO5JOZ";

// Build the URL correctly
String baseURL = "https://api.thingspeak.com/talkbacks/" + talkBackID + "/commands/execute?api_key=" + apiKey;

WiFiClientSecure client;  // Secure client for HTTPS
HTTPClient http;

void setup() {
  Serial.begin(115200);
  pinMode(LED, OUTPUT);  // Initialize LED pin as output

  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi connected");

  client.setInsecure();  // Skip SSL certificate verification (easy way)
}

void loop() {
  if (WiFi.status() == WL_CONNECTED) {
    http.begin(client, baseURL);  // Start HTTPS request
    int httpCode = http.GET();

    if (httpCode == HTTP_CODE_OK) {   // Check for successful response
      String command = http.getString();
      command.trim(); // remove spaces/newlines

      Serial.print("Received command: ");
      Serial.println(command);

      if (command == "ON") {
        Serial.println("Turning ON LED");
        digitalWrite(LED, HIGH);
      } 
      else if (command == "OFF") {
        Serial.println("Turning OFF LED");
        digitalWrite(LED, LOW);
      } 
      else if (command.length() > 0) {
        Serial.println("Unknown command received");
      } 
      else {
        Serial.println("No command in queue");
      }
    } 
    else {
      Serial.printf("HTTP error: %d\n", httpCode);
    }
    http.end();
  } 
  else {
    Serial.println("WiFi Disconnected");
  }

  delay(5000); // Check every 5 seconds
}
