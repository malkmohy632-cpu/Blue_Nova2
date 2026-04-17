
// - Clean water / Air: ~750 raw → 0 NTU
// - Turbid water: ~400 raw → ~65 NTU
float readTurbidity()
{
  int rawValue = analogRead(TURBIDITY_PIN);
  
  float ntu;
  
  if (rawValue >= 750)
  {
    ntu = 0.0;  
  }
  else if (rawValue <= 100)
  {
    ntu = 100.0;  
  }
  else
  {
    ntu = (750.0 - rawValue) * 100.0 / 650.0;
  }
  
  ntu = constrain(ntu, 0, 100);
  
  Serial.print("Turbidity - Raw: ");
  Serial.print(rawValue);
  Serial.print(" -> NTU: ");
  Serial.println(ntu);
  
  return ntu;
}