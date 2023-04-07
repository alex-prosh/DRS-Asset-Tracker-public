/*
  Reading multiple RFID tags, simultaneously!
  By: Nathan Seidle @ SparkFun Electronics
  Date: October 3rd, 2016
  https://github.com/sparkfun/Simultaneous_RFID_Tag_Reader

  Constantly reads and outputs any tags heard

  If using the Simultaneous RFID Tag Reader (SRTR) shield, make sure the serial slide
  switch is in the 'SW-UART' position
*/

#include "SparkFun_UHF_RFID_Reader.h" //Library for controlling the M6E Nano module
#include <map>
#include <vector>
#include <sstream>

#include <WiFi.h>
#include "time.h"
#include "sntp.h"
#include <string.h>
#include <HTTPClient.h>
#include <sstream>
#include <ArduinoJson.h>
#include <ESP32Time.h>




// if you plan to use softserial:  initalize that here, else comment it out the 2 lines
// #include <SoftwareSerial.h> //Used for transmitting to the device
// SoftwareSerial softSerial(2, 3); //RX, TX

// define the serial port to use (E.g. softSerial, Serial1 etc)
#define NanoSerial Serial2
#define READPOWER 500

/////////////////////////////////////////////////////////////
/* define driver debug
 * 0 : no messages
 * 1 : request sending and receiving
*////////////////////////////////////////////////////////////
#define DEBUG 0

/////////////////////////////////////////////////////////////
/* define Region for Nano to operate
 * This will select the correct unlicensed frequency to use
 * in you area. Valid options :
 *
 * REGION_INDIA        REGION_JAPAN     REGION_CHINA
 * REGION_KOREA        REGION_AUSTRALIA REGION_NEWZEALAND
 * REGION_NORTHAMERICA REGION_EUROPE    REGION_OPEN
*////////////////////////////////////////////////////////////
#define NANOREGION REGION_NORTHAMERICA
#define SCANNERNAME "dev_test_scanner"

#define WIFI_TIMEOUT_MS 30000

#define redPin 12
#define greenPin 14
#define bluePin 27
//***************************************************
//       NO CHANGES NEEDED BEYOND THIS POINT        *
//***************************************************

long ledStart;
long hold = 0;
bool rfidConnected = false;
int curRed = 0, curBlue = 0, curGreen = 0;


std::string to_string(int i)
{
    std::ostringstream os;
    os << i;
    return os.str();
}


const char* ssid       = "NETGEAR89";
const char* password   = "chummysheep003";

char jsonOutput[128];

int t = 2000;
std::map<std::string, int> last_seen;
std::stringstream ss;
HTTPClient http;
WiFiClient client;

ESP32Time rtc(-8 * 3600);  // offset in seconds GMT+1

RFID nano; //Create instance

bool RFIDWorking;
bool WiFiWorking;

void blinkLED(void * parameters) {
  for (;;) {
    if (millis() % 1000) {
      nano.getVersion();
      RFIDWorking = nano.msg[0] == ALL_GOOD;
      WiFiWorking = WiFi.status() == WL_CONNECTED;
    }

    if (RFIDWorking) {
      if (!WiFiWorking) {
        blinkColor(0, 0, 255, 1000);        
      } else {
        setColor(0, 255, 0);
      }
    } else {
      blinkColor(255, 0, 0, 1000);
    }
  }
}

void keepWiFiAlive(void * parameters) {
  for (;;) {
    if (WiFi.status() == WL_CONNECTED) {
      vTaskDelay(10000 / portTICK_PERIOD_MS);
      WiFiWorking = true;
      continue;
    }

    WiFiWorking = false;
    Serial.println("WiFI Disconnected, Attempting to reconnect...");
    Serial.printf("Connecting to %s ", ssid);
    WiFi.begin(ssid, password);
    unsigned long startAttemptTime = millis();
    while (WiFi.status() != WL_CONNECTED && millis() - startAttemptTime < WIFI_TIMEOUT_MS) {
        vTaskDelay(500 / portTICK_PERIOD_MS);
        Serial.print(".");
    }

    if (WiFi.status() == WL_CONNECTED) Serial.println(" CONNECTED");
    else {
      Serial.println(" FAILED");
      vTaskDelay(30000 / portTICK_PERIOD_MS);
    }
  }
}

void setColor(int r, int g, int b) {
  if (r != curRed) analogWrite(redPin, r);
  if (g != curGreen) analogWrite(greenPin, g);
  if (b != curBlue) analogWrite(bluePin, b);

  curRed = r;
  curGreen = g;
  curBlue = b;
}

void blinkColor(int r, int g, int b, int mills) {
  if (millis() % mills < mills/2) {
    setColor(r, g, b);
  } else resetLED();
}

void resetLED() {
  setColor(0, 0, 0);
}

void setup()
{
  pinMode(redPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  pinMode(bluePin, OUTPUT);

  setColor(255, 0, 0);

  Serial.begin(115200);

  while (!Serial); //Wait for the serial port to come online

  xTaskCreatePinnedToCore(
    keepWiFiAlive,
    "Keep WiFI Alive",
    5000,
    NULL,
    1,
    NULL,
    CONFIG_ARDUINO_RUNNING_CORE
  );

  // Serial.printf("Connecting to %s ", ssid);
  // WiFi.begin(ssid, password);
  // while (WiFi.status() != WL_CONNECTED) {
  //     delay(500);
  //     Serial.print(".");
  // }
  // Serial.println(" CONNECTED");

  if (!syncTimeWithServer()) Serial.println("unable to sync with server");

  if (DEBUG) nano.enableDebugging(Serial);

  while (setupNano(38400) == false) //Configure nano to run at baud rate
  {
    Serial.println(F("Module failed to respond. Please check wiring."));
    rfidConnected = false;
    // while (1); //Freeze!
  } 

    rfidConnected = true;
    xTaskCreatePinnedToCore(
    blinkLED,
    "Blink LED",
    3000,
    NULL,
    2,
    NULL,
    CONFIG_ARDUINO_RUNNING_CORE
    );
  

  nano.setRegion(NANOREGION); //Set to the right region

  nano.setReadPower(READPOWER); //5.00 dBm. Higher values may caues USB port to brown out
  //Max Read TX Power is 27.00 dBm and may cause temperature-limit throttling
  
  nano.startReading(); //Begin scanning for tags
}



std::string mac = WiFi.macAddress().c_str();



void loop()
{
  if (millis() >= hold + ledStart) {
    if (rfidConnected) {
      if (WiFi.status() == WL_CONNECTED) {
        setColor(0, 255, 0);
      } else {
        blinkColor(0, 0, 255, 1000);
      }
    }
    else blinkColor(255, 0, 0, 1000);
  }
  

  if (millis() % 10000 == 0) {
    if (!syncTimeWithServer()) Serial.println("unable to sync with server");
  }
  if (nano.check() == true) //Check to see if any new data has come in from module
  {
    byte responseType = nano.parseResponse(); //Break response into tag ID, RSSI, frequency, and timestamp

    if (responseType == RESPONSE_IS_KEEPALIVE)
    {
      Serial.print(F("S."));
    }
    else if (responseType == RESPONSE_IS_TAGFOUND) // we have found a tag!
    {
      
      ss.str("");
      //If we have a full record we can pull out the fun bits
      int rssi = nano.getTagRSSI(); //Get the RSSI for this tag read

      long freq = nano.getTagFreq(); //Get the frequency this tag was detected at

      long timeStamp = nano.getTagTimestamp(); //Get the time this was read, (ms) since last keep-alive message

      byte tagEPCBytes = nano.getTagEPCBytes(); //Get the number of bytes of EPC from response

      for (byte x = 0 ; x < tagEPCBytes ; x++)
      {
        ss << std::uppercase << std::hex << (int)nano.msg[31 + x];
      }
      std::string id = ss.str();

      
      if (last_seen.count(id) && millis() - last_seen[id] < t) {
        last_seen[id] = millis();
        return;
      }

      // if (millis() >= hold + ledStart) {
      //   setColor(255, 255, 255);
      //   hold = 350;
      //   ledStart = millis();
      // }

      // for(const auto& elem : last_seen)
      // {
      //   Serial.print("first val: ");
      //   Serial.println(elem.first.c_str());
      //   Serial.print("second val: ");
      //   Serial.println(std::to_string(elem.second).c_str());
      // }
      // Serial.println(last_seen.count(id));
      // Serial.println(millis() - last_seen[id]);

      // Serial.println(id.c_str());
      Serial.println();
      Serial.print(F(" rssi["));
      Serial.print(rssi);
      Serial.print(F("]"));

      Serial.print(F(" freq["));
      Serial.print(freq);
      Serial.print(F("]"));

      Serial.print(F(" time["));
      Serial.print(timeStamp);
      Serial.print(F("]"));

      //Print EPC bytes, this is a subsection of bytes from the response/msg array
      Serial.print(F(" epc["));
      for (byte x = 0 ; x < tagEPCBytes ; x++)
      {
        if (nano.msg[31 + x] < 0x10) Serial.print(F("0")); //Pretty print
        Serial.print(nano.msg[31 + x], HEX);
        Serial.print(F(" "));
      }
      Serial.print(F("]"));

      Serial.println();
      Serial.println();
      last_seen[id] = millis();
      // Serial.print("cur id is ");
      // Serial.println(id.c_str());
      // Serial.println(std::stoi(id));
      if (WiFi.status() == WL_CONNECTED) {
        sendToHTTP(id, mac);
      }
    }
    else if (responseType == ERROR_CORRUPT_RESPONSE)
    {
      Serial.println("Bad CRC");
    }
    else
    {
      //Unknown response
      Serial.print("Unknown error");
    }
  }
}

void printLocalTime()
{
  struct timeval tv;
  if (gettimeofday(&tv, NULL)!= 0) {
    Serial.println("Failed to obtain time");
    return;
  }
  Serial.print("TimeVal-sec = ");
  Serial.print(tv.tv_sec);
  Serial.print(" ");
  Serial.print("TimeVal-usec = ");
  Serial.print(tv.tv_usec);
  Serial.println();
}

void sendToHTTP(std::string id, std::string scannerID) {

  http.begin(client, "http://10.0.0.4:5000/post-data");
  http.addHeader("Content-Type", "application/json");
  
  // const size_t CAPACITY = JSON_OBJECT_SIZE(1);
  StaticJsonDocument<128> doc;

  // JsonObject object = doc.to<JsonObject>();
  doc["scannerID"] = scannerID;
  doc["epc"] = id;
  doc["client_ts"] = rtc.getTime("%D %T");

  serializeJson(doc, jsonOutput);

  int httpCode = http.POST(String(jsonOutput));
  if (httpCode > 0) {
    String response = http.getString();
    Serial.println(response);
  } else {
    Serial.println("Error sending request");
    setColor(255, 0, 0);
    hold = 500;
    ledStart = millis();
  }
  http.end();
}

bool syncTimeWithServer() {
  if (WiFi.status() != WL_CONNECTED) return false;
  StaticJsonDocument<96> doc;
  unsigned long startTime = millis();
  http.begin("http://10.0.0.4:5000/get-time");
  int httpCode = http.GET();
  if (httpCode == HTTP_CODE_OK) {
    String response = http.getString();

    // Parse the JSON response
    DeserializationError error = deserializeJson(doc, response);

    // Test if parsing succeeds.
    if (error) {
      Serial.print(F("deserializeJson() failed: "));
      Serial.println(error.f_str());
      return false;
    }
    unsigned long timeDelta = millis() - startTime;
    long serverTime = doc["time"];
    long adjustedTime = serverTime + timeDelta / (1000);
    rtc.setTime(adjustedTime);
    Serial.println("successful time sync ");
    Serial.print(rtc.getDateTime()); 
    return true;
  } else Serial.println("unable to connect to HTTP server");
  return false;
}



// bool syncTimeWithServer() {
//   unsigned long startTime = millis();
//   http.begin("http://10.0.0.5:5000/get-time");
//   int httpCode = http.GET();
//   if (httpCode == HTTP_CODE_OK) {
//     String response = http.getString();

//     // Parse the JSON response
//     DynamicJsonDocument doc(1024);
//     deserializeJson(doc, response);
//     long serverTime = doc["time"];


//     // Calculate the time difference between the esp32 and the server
//     unsigned long deltaTime = (startTime - millis()) / 2;

//     // if delay is too long restart process
//     if (deltaTime > 3000) { 
//       Serial.println("time sync with server took too long, Retrying...");
//       return false; 
//     }
    
//     // Calculate the server time in seconds with adjustment
//     time_t finalTime = (serverTime + deltaTime) / 1000;

//     // Set the time on the esp32's internal clock
//     struct timeval tv;
//     tv.tv_sec = finalTime;
//     tv.tv_usec = 0;
//     settimeofday(&tv, NULL);
    
//     Serial.println();
//     Serial.print("Time set successfully (delta = ");
//     Serial.print(deltaTime);
//     Serial.println(")");
//   } else {
//     Serial.println("Failed to fetch time");
//   }
//   http.end();
// }


//Gracefully handles a reader that is already configured and already reading continuously
//Because Stream does not have a .begin() we have to do this outside the library
boolean setupNano(long baudRate)
{
  nano.begin(NanoSerial); //Tell the library to communicate over serial port

  //Test to see if we are already connected to a module
  //This would be the case if the Arduino has been reprogrammed and the module has stayed powered
  NanoSerial.begin(baudRate); //For this test, assume module is already at our desired baud rate
  while(!NanoSerial); //Wait for port to open

  //About 200ms from power on the module will send its firmware version at 115200. We need to ignore this.
  while(NanoSerial.available()) NanoSerial.read();

  nano.getVersion();

  if (nano.msg[0] == ERROR_WRONG_OPCODE_RESPONSE)
  {
    //This happens if the baud rate is correct but the module is doing a ccontinuous read
    nano.stopReading();

    Serial.println(F("Module continuously reading. Asking it to stop..."));

    delay(1500);
  }

  else if (nano.msg[0] != ALL_GOOD)
  {
    //The module did not respond so assume it's just been powered on and communicating at 115200bps
    NanoSerial.begin(115200); //Start software serial at 115200

    nano.setBaud(baudRate); //Tell the module to go to the chosen baud rate. Ignore the response msg

    NanoSerial.begin(baudRate); //Start the serial port, this time at user's chosen baud rate

    //Test the connection
    nano.getVersion();
    if (nano.msg[0] != ALL_GOOD) return (false); //Something is not right
  }

  //The M6E has these settings no matter what
  nano.setTagProtocol(); //Set protocol to GEN2

  nano.setAntennaPort(); //Set TX/RX antenna ports to 1

  return (true); //We are ready to rock
}





