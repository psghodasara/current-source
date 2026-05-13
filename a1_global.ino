#include <Arduino.h>                  //Required for Web-Server
//#include <ESPAsyncTCP.h>              //Required for Web-Server
#include <ESPAsyncWebServer.h>        //Required for Web-Server
#include <LittleFS.h>                 //Required for file system
#include <ESP8266WiFi.h>              //Required for OTA
#include <ESP8266mDNS.h>              //Required for OTA
#include <WiFiUdp.h>                  //Required for OTA
#include <ArduinoOTA.h>               //Required for OTA

#include <Adafruit_MCP4725.h>         //Required for MCP4725
#include<ADS1115_WE.h> 
#include<Wire.h>

#include <CircularBuffer.h>

#define MCP4725In A0
#define I2C_ADDRESS 0x48

AsyncWebServer server(80);

Adafruit_MCP4725 MCP4725;
Adafruit_MCP4725 MCP4725_2;
ADS1115_WE adc = ADS1115_WE(I2C_ADDRESS);

String strSSID;
String strPassword;
unsigned long previousMillis1 = 0, previousMillis2 = 0;
unsigned long setCurrentMillis = 0;

bool blWiFiMode = false;                     // if 0 then as station, if 1 then as hotspot 
bool blSuccessLampOn = false;                // status of connection success lamp 
int intWifiTimeout = 10;

const int numReadings = 10;
CircularBuffer<double, numReadings> dblWeightReadings;                                 // uses 988 bytes
double dblAverageReading = 0;
double results;
float multiplier = 0.0078125F; 
float volts0 = 0.0, volts1 = 0.0, volts2 = 0.0, volts3 = 0.0;

float fltDACSupVolt = 3.3;
long lngDacCount = 0, lngDacCount2 = 2048;
//float DAC1CountPerMa = 134.9527F;
float DAC1CountPerMa = 150.27F;
float DAC1ZeroAdj = 218.00F;
float DAC2CountPerMa = 1539.00F;
float fltCurrentSetpt = 0;
float fltMilliAmp = 0;
float fltError = 0;
float fltVoltageSetpt;

bool blMode = 0;    //  0 = MANUAL, 1 = AUT

/******************************************************************************************************************************************************
//  Functions in a2_Setup...                                                                                                      
//*****************************************************************************************************************************************************/
void setup();
void connectWiFi();
void serverSetup();

/******************************************************************************************************************************************************
//  Functions in b1_function...                                                                                                      
//*****************************************************************************************************************************************************/
void setCurrent(float desiredCurrent_mA);
void setOutputOfMcp4725(long lngRequiredCount);
void setOutputOfMcp4725_2(long lngRequiredCount2);
void readMilliVolt();
float readChannel(ADS1115_MUX channel);
void correctError();

/******************************************************************************************************************************************************
//  Functions in c1_webpage...                                                                                                      
//*****************************************************************************************************************************************************/
void setting(AsyncWebServerRequest *request);
void settingR(AsyncWebServerRequest *request);
void errorPage(AsyncWebServerRequest *request, String strError);
void test1(AsyncWebServerRequest *request);
void updateValue(AsyncWebServerRequest *request);
void updateValue2(AsyncWebServerRequest *request);
