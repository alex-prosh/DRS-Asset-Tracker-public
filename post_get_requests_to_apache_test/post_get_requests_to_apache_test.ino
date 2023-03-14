#include <WiFi.h>
#include "time.h"
#include "sntp.h"
#include <string.h>
#include <HTTPClient.h>
#include <sstream>

std::string to_string(int i)
{
    std::ostringstream os;
    os << i;
    return os.str();
}

const char* ssid       = "NETGEAR89";
const char* password   = "chummysheep003";

int i = 0;

void setup()
{
  Serial.begin(115200);

  Serial.printf("Connecting to %s ", ssid);
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
      delay(500);
      Serial.print(".");
  }
  Serial.println(" CONNECTED");

}

void loop()
{
  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;
    WiFiClient client;

    http.begin(client, "http://192.168.1.219/post-data");
    http.addHeader("Content-Type", "application/json");
    
    String data = "{\"key\": \"test, " + String(i++) + " hello world from esp32\"}";
    int httpCode = http.POST(data);
    if (httpCode > 0) {
      String response = http.getString();
      Serial.println(response);
    } else {
      Serial.println("Error sending request");
    }
    http.end();
    delay(5000);
  }

}
