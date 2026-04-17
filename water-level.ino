// Output: HIGH (water OK) / LOW (water low)
float readWaterLevel()
{
  int sensorState = digitalRead(FLOAT_SENSOR_PIN);
  if (sensorState == LOW)
  {
    Serial.println("Water Level: OK ");
    return 1.0;   
  }
  else
  {
    Serial.println("Water Level: LOW ");
    return 0.0;   //LOW
  }
}