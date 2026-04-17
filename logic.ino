//TEMPERATURE
void stopPeltier() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  analogWrite(ENA, 0);
  delay(500); 
}
void controlTemperature(float temp)
{
  int powerLevel = 170; 
  Serial.print("Temperature Control: ");
  
  if (temp < TEMP_MIN)
  {
    stopPeltier(); 
    digitalWrite(fan, HIGH);    
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, HIGH);
    analogWrite(ENA, powerLevel);
    Serial.println("Heating ON");
  }
  else if (temp > TEMP_MAX)
  {
    stopPeltier(); 
    digitalWrite(fan, HIGH);  
    digitalWrite(IN1, HIGH);
    digitalWrite(IN2, LOW);
    analogWrite(ENA, powerLevel);
    Serial.println("Cooling ON");
  }
  else
  {
    
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, LOW);
    analogWrite(ENA, 0);
    digitalWrite(fan, LOW); 
    Serial.println("System Sleep - Temp OK");
  }
}
//water level
void controlWaterLevel(bool isWaterLow)
{
  Serial.print("Water Level Control: ");
  
  if (isWaterLow)
  {
    digitalWrite(WATER_PUMP_PIN, HIGH);
    Serial.println("Water Pump ON - Refilling");
  }
  else
  {
    digitalWrite(WATER_PUMP_PIN, LOW);
    Serial.println("Water Pump OFF");
  }
}

//TURBIDITY
void controlTurbidity(float turb)
{
  Serial.print("Turbidity Control: ");
  
  if (turb > TURB_MAX)     
  {
    digitalWrite(FILTER_PIN, HIGH);
    Serial.println("Filtration ON");
  }
  else
  {
    digitalWrite(FILTER_PIN, LOW);
    Serial.println("Filtration OFF");
  }
}

//OXYGEN CONTROL
void controlOxygen(float temp)
{
  Serial.print("Oxygen Control: ");
  
  if (temp > 28.0)
  {
    digitalWrite(OXYGEN_PIN, HIGH);
    Serial.println("Oxygen Pump ON");
  }
  else
  {
    digitalWrite(OXYGEN_PIN, LOW);
    Serial.println("Oxygen Pump OFF");
  }
}