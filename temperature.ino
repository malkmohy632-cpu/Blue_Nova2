
// TEMPERATURE SENSOR (DS18B20)

float readTemperature()
{
  sensors.requestTemperatures();
  
  float tempC = sensors.getTempCByIndex(0);
  
  if (tempC == DEVICE_DISCONNECTED_C)
  {
    Serial.println("ERROR: Temperature sensor disconnected!");
    return 25.0;
  }
  
  Serial.print("Temperature read: ");
  Serial.print(tempC);
  Serial.println(" °C");
  
  return tempC;
}