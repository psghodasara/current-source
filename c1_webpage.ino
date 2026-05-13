/******************************************************************************************************************************************************
//  Function for displaying Settings web page...                                                                                                      
//*****************************************************************************************************************************************************/
void setting(AsyncWebServerRequest *request) {
String strWebPage1 = "<!DOCTYPE html>"
"<html>"
"<head><meta name='viewport' content='width=device-width, initial-scale=1'>"
"<style>"
"input{width:90%; font-size:22px; border:2px solid #aaa; border-radius:10px; margin:4px 0; outline:none;"
        "padding:8px; box-sizing:border-box;}"
"input[type=text]:focus{border-color:dodgerBlue; box-shadow:0 0 8px 0 dodgerBlue;}"  
"input[type=submit]{background-color:#4CAF50; color:white}"        
"table,th,td{border: 0px solid black;font-size: 25px;}th,td{padding:10px; text-align: left;}"
"table{border-spacing: 6px; border: 0px solid black;}"
"</style>"
"</head>"
"<body bgcolor='#d6c6c0'>"
"<form action='/settingR.html' method='POST'>";
strWebPage1 = strWebPage1 + 
"ENTER VOLTAGE SETPOINT IN mA (MAX 6 CHAR)"
"<input type='text' name='ssd' value='" + fltCurrentSetpt + "'><br>";
strWebPage1 = strWebPage1 + "<input type='submit' name='Button' style='font-size: 25px;'Value='SUBMIT'>"
"<br><br><a href='/test1.html'>Index Page</a>"
"</form></body></html>";
request->send(200, "text/html", strWebPage1);
}

/******************************************************************************************************************************************************
//  Function for process setting page response...                                                                                                      
//*****************************************************************************************************************************************************/
void settingR(AsyncWebServerRequest *request) {
  String strError; 
  strError = "";
  
  if (request->hasParam("ssd", true)) {
    String strTempSSID = request->getParam("ssd", true)->value();
    
    if ((strTempSSID.length()>0)&&(strTempSSID.length()<7)){
      fltCurrentSetpt = strTempSSID.toFloat();
      Serial.println(fltCurrentSetpt);
      setCurrent(fltCurrentSetpt);
    }
    else{
      strError = strError + "Error in Name of WiFi SSID\n";   
    }
  }

  if (strError.length() < 3){
  }
  else{
    errorPage(request, strError);
  }
  setting(request);
}

/******************************************************************************************************************************************************
//  Function for display error page...                                                                                                      
//*****************************************************************************************************************************************************/
void errorPage(AsyncWebServerRequest *request, String strError) {
uint8_t i;
  String strWebPage1 = "<!DOCTYPE html>"
"<html>"
"<head><meta name='viewport' content='width=device-width, initial-scale=1'>"
"</head>"
"<body>"
"<h2>Select Group of Light</h2>" + strError + "</body></html>";
request->send(200, "text/html", strWebPage1);
}

/******************************************************************************************************/
/* Function for displaying test web page...
/*****************************************************************************************************/
void test1(AsyncWebServerRequest *request) {
  File file = LittleFS.open("/test1.html", "r");
  if (!file) {
    request->send(200, "text/plain", "File Not Found");
    return;
  }
  else{
    file.close();
    request->send(LittleFS, "/test1.html", "text/html");  
  }
}  
