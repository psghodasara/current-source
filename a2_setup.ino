void setup() {
  Wire.begin();
  Serial.begin(115200);
  Serial.println("Booting");
  
  MCP4725.begin(0x60); // The I2C Address of my module 
  MCP4725_2.begin(0x61); // The I2C Address of my module 
  
  delay(1000);
  setOutputOfMcp4725(lngDacCount);
  delay(1000);
  setOutputOfMcp4725_2(lngDacCount2);
  
  LittleFS.begin();

  strSSID = "Moto Fusion";
  strPassword = "Moto Fusion";

  ArduinoOTA.begin();
  connectWiFi();
  serverSetup();
  Serial.println("Ready");
  if(!adc.init()){
    Serial.println("ADS1115 not connected!");
  }
  /* Set the voltage range of the ADC to adjust the gain
   * Please note that you must not apply more than VDD + 0.3V to the input pins!
   * 
   * ADS1115_RANGE_6144  ->  +/- 6144 mV
   * ADS1115_RANGE_4096  ->  +/- 4096 mV
   * ADS1115_RANGE_2048  ->  +/- 2048 mV (default)
   * ADS1115_RANGE_1024  ->  +/- 1024 mV
   * ADS1115_RANGE_0512  ->  +/- 512 mV
   * ADS1115_RANGE_0256  ->  +/- 256 mV
   */
  adc.setVoltageRange_mV(ADS1115_RANGE_0256); //comment line/change parameter to change range

  /* Set the inputs to be compared
   *  
   *  ADS1115_COMP_0_1    ->  compares 0 with 1 (default)
   *  ADS1115_COMP_0_3    ->  compares 0 with 3
   *  ADS1115_COMP_1_3    ->  compares 1 with 3
   *  ADS1115_COMP_2_3    ->  compares 2 with 3
   *  ADS1115_COMP_0_GND  ->  compares 0 with GND
   *  ADS1115_COMP_1_GND  ->  compares 1 with GND
   *  ADS1115_COMP_2_GND  ->  compares 2 with GND
   *  ADS1115_COMP_3_GND  ->  compares 3 with GND
   */
//  adc.setCompareChannels(ADS1115_COMP_0_GND); //uncomment if you want to change the default
  
   /* Set the conversion rate in SPS (samples per second)
   * Options should be self-explaining: 
   * 
   *  ADS1115_8_SPS 
   *  ADS1115_16_SPS  
   *  ADS1115_32_SPS 
   *  ADS1115_64_SPS  
   *  ADS1115_128_SPS (default)
   *  ADS1115_250_SPS 
   *  ADS1115_475_SPS 
   *  ADS1115_860_SPS 
   */
  adc.setConvRate(ADS1115_8_SPS); //uncomment if you want to change the default
  /* Set continuous or single shot mode:
   * 
   *  ADS1115_CONTINUOUS  ->  continuous mode
   *  ADS1115_SINGLE     ->  single shot mode (default)
   */
  adc.setMeasureMode(ADS1115_CONTINUOUS); //uncomment if you want to change the default
}

/******************************************************************************************************************************************************
//  Connect WiFi Function...                                                                                                      
//*****************************************************************************************************************************************************/
void connectWiFi() {
  char ssid[20], password[20];
  strSSID.toCharArray(ssid, 20);
  strPassword.toCharArray(password, 20);
  
  WiFi.disconnect(true);
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);
  
  while ( !(blWiFiMode) && (WiFi.status() != WL_CONNECTED) ){
    delay(500);
    if (millis() >= (intWifiTimeout*1000)){
      blWiFiMode = true;
    }
  }
  
  if  (blWiFiMode){
    Serial.println("Wifi Access Point");
    String strMacAddress;
    strMacAddress = WiFi.macAddress();
    strSSID = "DAC-";
    strSSID = strSSID + "-" + strMacAddress.substring(9);       //Wi-Fi ssid = Bell- + last 6 digits of MAC address
    strPassword = "abc12345";
    strSSID.toCharArray(ssid, 20);
    strPassword.toCharArray(password, 20);
    WiFi.disconnect(true);
    WiFi.mode(WIFI_AP);
    WiFi.softAP(ssid, password);
    blWiFiMode = false;
 }
}

/******************************************************************************************************************************************************
//  Server Setup Function...                                                                                                      
//*****************************************************************************************************************************************************/
void serverSetup() {
    server.on("/", HTTP_GET, [](AsyncWebServerRequest *request){
        setting(request);
        //request->send(200, "text/plain", "Hello, world");
    });
    server.on("/setting.html", HTTP_GET, [](AsyncWebServerRequest *request){
        setting(request);
        //request->send(200, "text/plain", "Hello, world");
    });
    server.on("/settingR.html", HTTP_POST, [](AsyncWebServerRequest *request){
        settingR(request);
        //request->send(200, "text/plain", "Hello, world");
    });
    server.on("/test1.html", HTTP_GET, [](AsyncWebServerRequest *request){
        test1(request);
    //request->send(200, "text/plain", "Hello, world");
    });
    server.on("/update-value", HTTP_POST, [](AsyncWebServerRequest *request){
      // Placeholder response since we handle the body below
      Serial.println("1");
      request->send(200, "text/plain", "Value Updated");
      }, nullptr, [](AsyncWebServerRequest *request, uint8_t *data, size_t len, size_t index, size_t total) {
        Serial.println("2");
        String body = "";
        for (size_t i = 0; i < len; i++) {
          body += (char)data[i];
        }
        Serial.println(body);
        int change = body.toInt(); // Convert the body string to an integer
        Serial.println(change);
        lngDacCount = lngDacCount + change;
        setOutputOfMcp4725(lngDacCount);
        Serial.printf("Updated Value: %d\n", lngDacCount);
        String strTemp1 = String(lngDacCount);
        request->send(200, "text/plain", strTemp1);
    });
    server.on("/update-value2", HTTP_POST, [](AsyncWebServerRequest *request){
      // Placeholder response since we handle the body below
      Serial.println("1");
      request->send(200, "text/plain", "Value Updated");
      }, nullptr, [](AsyncWebServerRequest *request, uint8_t *data, size_t len, size_t index, size_t total) {
        Serial.println("2");
        String body = "";
        for (size_t i = 0; i < len; i++) {
          body += (char)data[i];
        }
        Serial.println(body);
        int change = body.toInt(); // Convert the body string to an integer
        Serial.println(change);
        lngDacCount2 = lngDacCount2 + change;
        setOutputOfMcp4725_2(lngDacCount2);
        Serial.printf("Updated Value: %d\n", lngDacCount2);
        request->send(200, "text/plain", String(lngDacCount2));
    });
    // Serve the current value
    server.on("/get-voltage", HTTP_GET, [](AsyncWebServerRequest *request){
        request->send(200, "text/plain", String(volts0, 4));
    });
    server.on("/update-value3", HTTP_POST, [](AsyncWebServerRequest *request){
      // Placeholder response since we handle the body below
      Serial.println("1");
      request->send(200, "text/plain", "Value Updated");
      }, nullptr, [](AsyncWebServerRequest *request, uint8_t *data, size_t len, size_t index, size_t total) {
        Serial.println("2");
        String body = "";
        for (size_t i = 0; i < len; i++) {
          body += (char)data[i];
        }
        Serial.println(body);
        int change = body.toInt(); // Convert the body string to an integer
        Serial.println(change);
        if (change==0) {
          blMode = 0;
        }
        else {
          blMode = 1;
        }
        request->send(200, "text/plain", String(blMode));
    });

  // Start the server
    server.begin();
}
