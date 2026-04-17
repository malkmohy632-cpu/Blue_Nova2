// ============================================================
// UTILITY FUNCTIONS
// ============================================================

void printAllReadings(float temp, bool isWaterLow, float turb)
{
  Serial.println("========================================");
  Serial.println("         CURRENT READINGS");
  Serial.println("========================================");
  
  Serial.print("Temperature : ");
  Serial.print(temp);
  Serial.println(" °C");
  
  Serial.print("Water Level : ");
  if (isWaterLow)
    Serial.println("LOW (Need refill)");
  else
    Serial.println("HIGH (OK)");
  
  Serial.print("Turbidity   : ");
  Serial.print(turb);
  Serial.println(" NTU");
  
  Serial.println("========================================");
}
