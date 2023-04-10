/*
  Reading multiple RFID tags, simultaneously!
  By: Nathan Seidle @ SparkFun Electronics
  Date: October 3rd, 2016
  https://github.com/sparkfun/Simultaneous_RFID_Tag_Reader

  Constantly reads and outputs any tags heard

  If using the Simultaneous RFID Tag Reader (SRTR) shield, make sure the serial slide
  switch is in the 'SW-UART' position
*/


#include <map>
#include <vector>
#include <sstream>
#include <queue>
#include <utility>
#include <string>
#include <iostream>


#include <WiFi.h>
#include <HTTPClient.h>

#include "SparkFun_UHF_RFID_Reader.h" //Library for controlling the M6E Nano module
#include <ArduinoJson.h>
#include <ESP32Time.h>


// if you plan to use softserial:  initalize that here, else comment it out the 2 lines
// #include <SoftwareSerial.h> //Used for transmitting to the device
// SoftwareSerial softSerial(2, 3); //RX, TX

// define the serial port to use (E.g. softSerial, Serial1 etc)
#define NanoSerial Serial2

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

RFID nano; //Create instance of Nano
bool tagFound = false;

//****** GLOBAL FLAG VARIABLES *******//
bool WiFiWorking = false;
bool RFIDWorking = false;
//****** END GLOBAL FLAG VARIABLES ****//


//*********WIFI ***********//
#define WIFI_TIMEOUT_MS 30000

HTTPClient http;
WiFiClient client;

const char* ssid       = "NETGEAR89";
const char* password   = "chummysheep003";

std::string mac = WiFi.macAddress().c_str();

void keepWiFiAlive(void * parameters) {

  for (;;) {

    if (WiFi.status() == WL_CONNECTED) {

      WiFiWorking = true;

      vTaskDelay(10000 / portTICK_PERIOD_MS);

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

    if (WiFi.status() == WL_CONNECTED) {

      Serial.println(" CONNECTED");

      WiFiWorking = true;

    }
    else {

      Serial.println(" FAILED");

      WiFiWorking = false;

      vTaskDelay(30000 / portTICK_PERIOD_MS);

    }
    Serial.println("keepWiFiAlive");
    Serial.println(uxTaskGetStackHighWaterMark(NULL));
  }
}
//*******END WIFI********//

//************TIME STUFF****************//
#define MAX_RTC_TIME_DIF 30000

#define SERVER_SYNC_PERIOD 60000

ESP32Time rtc(0);

bool settingTime = false;

void syncTimeWithServer() {

  settingTime = true;
  
  if (WiFi.status() != WL_CONNECTED) {
  
    Serial.println("WiFi not connected, could not sync time");
  
    settingTime = false;
    
    return;
  }

  StaticJsonDocument<96> doc;
  
  unsigned long startTime = millis();
  
  http.begin("http://10.0.0.4:5000/get-time");
  
  int httpCode = http.GET();
  
  if (httpCode != HTTP_CODE_OK) {
    
    Serial.println("Unable to connect to HTTP Server");

    settingTime = false;
    
    return;

  }
  
  String response = http.getString();

  // Parse the JSON response
  DeserializationError error = deserializeJson(doc, response);

  // Test if parsing succeeds.
  if (error) {
          
    Serial.print(F("deserializeJson() failed: "));

    Serial.println(error.f_str());

    settingTime = false;

    return;
  }

  unsigned long timeDelta = millis() - startTime;
  
  long serverTime = doc["time"];

  long adjustedTime = serverTime + timeDelta / (1000);

  long curTime = rtc.getLocalEpoch();

  if (abs(adjustedTime - curTime) > MAX_RTC_TIME_DIF)
  Serial.println("Large time difference detected... Possible power outage or server error");

  rtc.setTime(adjustedTime);
  
  Serial.println("successful time sync ");
  
  Serial.print(rtc.getDateTime()); 

  settingTime = false;
}

void syncTime(void * parameters) {
  while(1) {
    vTaskDelay(pdMS_TO_TICKS(SERVER_SYNC_PERIOD));

    syncTimeWithServer();

    Serial.println("syncTime");
    Serial.println(uxTaskGetStackHighWaterMark(NULL));
  }
}
//*************END TIME STUFF*********//

//*************LED STUFF*****************//
#define redPin 12
#define greenPin 14
#define bluePin 27

int curRed = 0;
int curGreen = 0;
int curBlue = 0;

void setLED(int r, int g, int b) {

  if (r != curRed) analogWrite(redPin, r);
  if (g != curGreen) analogWrite(greenPin, g);
  if (b != curBlue) analogWrite(bluePin, b);

  curRed = r;
  curGreen = g;
  curBlue = b;

}

void resetLED() {

  setLED(0, 0, 0);

}

//LED ASYNC LOOP

#define LED_LOOP_DELAY 20

void blinkLED(int r, int g, int b, int period) {

  setLED(r, g, b);

  vTaskDelay(pdMS_TO_TICKS(period / 2));

  resetLED();

  vTaskDelay(pdMS_TO_TICKS(period / 2 - LED_LOOP_DELAY));

}

#define RFID_TIMEOUT 1500
#define DETECT_HOLD_TIME 250

std::queue<bool> LEDTagQueue;

unsigned long RFIDLastResponse = 0;

void runLED(void * parameters) {

  for (;;) {

    RFIDWorking = (unsigned long)(millis() - RFIDLastResponse) < RFID_TIMEOUT;

    if (settingTime) setLED(255, 0, 255);

    else if (RFIDWorking) {

      if (!LEDTagQueue.empty()) {

        blinkLED(255, 255, 255, 500);

        LEDTagQueue.pop();

      }
      else if (WiFiWorking) setLED(0, 255, 0);
      
      else blinkLED(0, 0, 255, 1000);

    }

    else blinkLED(255, 0, 0, 1000);

    vTaskDelay(pdMS_TO_TICKS(LED_LOOP_DELAY)); // loop delay to prevent watchdog hanging  

    // Serial.println("blinkLED");
    // Serial.println(uxTaskGetStackHighWaterMark(NULL));
  }
}
//***************END LED STUFF*****************//

//***************EDGE DETECTOR*****************//
#define TAG_TIMEOUT 2000 //milliseconds before last seen to cause timeout

std::map<std::string, int> last_seen;
//*************END EDGE DETECTOR***************//


//**************GLOBAL QUEUE*******************//
std::queue<std::vector<std::string>> tagQueue;

void sendTagQueue(void * parameters) {

  while(true) {

    while (!tagQueue.empty()) {

      auto tag = tagQueue.front();

      if (sendToHTTP(tag[0], tag[1])) tagQueue.pop();
      
    }
    vTaskDelay(pdMS_TO_TICKS(LED_LOOP_DELAY)); // loop delay to prevent watchdog hanging

    // Serial.println("SendTagQueue");
    // Serial.println(uxTaskGetStackHighWaterMark(NULL));    
  }
}

bool sendToHTTP(std::string id, std::string ts) {

  http.begin(client, "http://10.0.0.4:5000/post-data");

  http.addHeader("Content-Type", "application/json");
  
  StaticJsonDocument<128> doc;

  doc["scannerID"] = mac;
  doc["epc"] = id;
  doc["client_ts"] = ts;

  char jsonOutput[128];

  serializeJson(doc, jsonOutput);

  int httpCode = http.POST(String(jsonOutput));

  if (httpCode > 0) {

    String response = http.getString();

    Serial.println(response);

    http.end();

    return true;

  } else {

    Serial.print("Error sending request HTTP Error Code ");
    
    Serial.println(httpCode);

    http.end();

    return false;
  }
}
//************END GLOBAL QUEUE*****************//

void setup()
{
  // Color LED 
  pinMode(redPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  pinMode(bluePin, OUTPUT);
  resetLED();

  Serial.begin(115200);
  while (!Serial); //Wait for the serial port to come online

  xTaskCreatePinnedToCore(
    keepWiFiAlive,
    "Keep WiFI Alive",
    2000,
    NULL,
    1,
    NULL,
    CONFIG_ARDUINO_RUNNING_CORE
  );

  xTaskCreatePinnedToCore(
    sendTagQueue,
    "Send to Tag Queue",
    2000,
    NULL,
    1,
    NULL,
    CONFIG_ARDUINO_RUNNING_CORE
  );

  xTaskCreatePinnedToCore(
    syncTime,
    "Sync Time Cycle",
    2500,
    NULL,
    1,
    NULL,
    CONFIG_ARDUINO_RUNNING_CORE
  );

  if (DEBUG) nano.enableDebugging(Serial);

  xTaskCreate(
    runLED,
    "run LED Cycle",
    1500,
    NULL,
    2,
    NULL
  );

  while (setupNano(38400) == false) //Configure nano to run at 38400bps
  {
    Serial.println(F("Module failed to respond. Please check wiring."));
  }

  RFIDWorking = true; // if we have made it past while loop, Nano is set up and we can update RFIDWorking Flag

  nano.setRegion(NANOREGION); //Set to the right region

  nano.setReadPower(500); //5.00 dBm. Higher values may caues USB port to brown out
  //Max Read TX Power is 27.00 dBm and may cause temperature-limit throttling

  nano.startReading(); //Begin scanning for tags
}

void loop()
{
  if (!RFIDWorking) {
    
    while (setupNano(38400) == false) Serial.println(F("Module failed to respond. Please check wiring."));

    RFIDLastResponse = millis();

    RFIDWorking = true;

    nano.getVersion();

    nano.startReading(); //Begin scanning for tags
  }
  
  if (nano.check() == true) //Check to see if any new data has come in from module
  {
    RFIDLastResponse = millis();

    byte responseType = nano.parseResponse(); //Break response into tag ID, RSSI, frequency, and timestamp

    if (responseType == RESPONSE_IS_KEEPALIVE)
    {
      Serial.print(F("S."));
    }
    else if (responseType == RESPONSE_IS_TAGFOUND)
    {
      //If we have a full record we can pull out the fun bits

      int rssi = nano.getTagRSSI(); //Get the RSSI for this tag read

      long freq = nano.getTagFreq(); //Get the frequency this tag was detected at

      long timeStamp = nano.getTagTimestamp(); //Get the time this was read, (ms) since last keep-alive message

      byte tagEPCBytes = nano.getTagEPCBytes(); //Get the number of bytes of EPC from response

      // get ID
      std::stringstream ss;
      for (byte i = 0; i < tagEPCBytes; i++) ss << std::uppercase << std::hex << (int)nano.msg[31 + i]; 
      std::string id = ss.str();

      // Check if we have seen this tag recently and return if we do
      if (last_seen.count(id) && millis() - last_seen[id] < TAG_TIMEOUT) {
        last_seen[id] = millis();
        return;
      }

      //If we have not returned, this is a new instance
      last_seen[id] = millis();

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

      tagQueue.push(std::vector<std::string>{id, rtc.getTime("%D %T").c_str()});
      LEDTagQueue.push(true);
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
    //This happens if the baud rate is correct but the module is doing a continuous read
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

