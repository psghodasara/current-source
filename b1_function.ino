/***********************************************************************************************************************************************
*****  Calculation of DAC Count from current   ************************************************************************************************************
***********************************************************************************************************************************************/
void setCurrent(float desiredCurrent_mA) {
  lngDacCount = 0;
  lngDacCount2 = 2048;
//  float DAC2Current = lngDacCount2 * (1 / DAC2CountPerMa); 
//  float DAC1Current = desiredCurrent_mA + DAC2Current; 
//  lngDacCount = round(DAC1Current * DAC1CountPerMa);
  lngDacCount = round((desiredCurrent_mA * DAC1CountPerMa) + DAC1ZeroAdj);
  setOutputOfMcp4725(lngDacCount);
  setOutputOfMcp4725_2(lngDacCount2);
  setCurrentMillis = millis();
  if(blMode){
    correctError();
  }
}


/***********************************************************************************************************************************************
*****  Set MCP4725 output as required.   *******************************************************************************************************
***********************************************************************************************************************************************/
void setOutputOfMcp4725(long lngRequiredCount){
  MCP4725.setVoltage(lngRequiredCount, false);
}

/***********************************************************************************************************************************************
*****  Set MCP4725 output as required.   *******************************************************************************************************
***********************************************************************************************************************************************/
void setOutputOfMcp4725_2(long lngRequiredCount){
  MCP4725_2.setVoltage(lngRequiredCount, false);
}

/***********************************************************************************************************************************************
*****  Average of milli volts   *******************************************************************************************************
***********************************************************************************************************************************************/
void readMilliVolt(){
  volts0 = readChannel(ADS1115_COMP_0_1);
  volts0 = (volts0 * 1.000833) - 0.012168;  // given by gemini 09-may-2026 !!
//  volts0 = volts0 * 1.00075;
//  volts0 = volts0 - 0.015;
//  volts0 = volts0 + 0.0546;
//  volts0 = volts0 + 0.0546;
//  volts0 = volts0 * 0.998766;
//  volts0 = volts0 + 0.302676;  // given by gemini 09-may-2026 !!
//  volts0 = volts0 + 0.4688;
//  volts0 = volts0 * 1.00085;
  fltMilliAmp = volts0 / 10;
  fltError = fltMilliAmp - fltCurrentSetpt; 
}  

/***********************************************************************************************************************************************
*****  Average of milli volts   *******************************************************************************************************
***********************************************************************************************************************************************/
float readChannel(ADS1115_MUX channel) {
  float voltage = 0.0;
  adc.setCompareChannels(channel);
  adc.startSingleMeasurement();
  while(adc.isBusy()){delay(0);}
  voltage = adc.getResult_mV(); // alternative: getResult_mV for Millivolt
  return voltage;
}

/***********************************************************************************************************************************************
*****  Set MCP4725 output as required.   *******************************************************************************************************
***********************************************************************************************************************************************/
void correctError(){
    int intCorrection = 0;
    int intCorrection2 = 0;
//    if (fltError > 0.01){
//      intCorrection = round(fltError * DAC1CountPerMa);
//      lngDacCount = lngDacCount - intCorrection;
//    }
//    else if (fltError < -0.01){
//      intCorrection = round(fltError * DAC1CountPerMa);
//      lngDacCount = lngDacCount - intCorrection;
//    }
    if (fltError > 0.002){
      intCorrection2 = round(fltError * DAC2CountPerMa);
      lngDacCount2 = lngDacCount2 + intCorrection2;
    }
    else if (fltError < -0.002){
      intCorrection2 = round(fltError * DAC2CountPerMa);
      lngDacCount2 = lngDacCount2 + intCorrection2;
    }
//  if (lngDacCount < 0 ) lngDacCount = 0;
  if (lngDacCount2 < 0 ) lngDacCount2 = 0;   
//  setOutputOfMcp4725(lngDacCount);
  setOutputOfMcp4725_2(lngDacCount2);
}
