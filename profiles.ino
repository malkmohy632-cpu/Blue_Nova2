void loadProfileFromEEPROM()
{
  int profile = EEPROM.read(PROFILE_ADDR);
  
  if (profile == 255 || profile > 2)
  {
    profile = 0;
    EEPROM.write(PROFILE_ADDR, profile);
  }
  
  switch(profile)
  {
    case 0:  // Shrimp
      TEMP_MIN = 24.0; TEMP_MAX = 26.0;
      TURB_MAX = 8.0;
      Serial.println("PROFILE: SHRIMP");
      break;
      
    case 1:  // Betta
      TEMP_MIN = 26.0; TEMP_MAX = 28.0;
      TURB_MAX = 10.0;
      Serial.println("PROFILE: BETTA");
      break;
      
    case 2:  // Goldfish
      TEMP_MIN = 22.0; TEMP_MAX = 24.0;
      TURB_MAX = 12.0;
      Serial.println("PROFILE: GOLDFISH");
      break;
  }
  
  Serial.print("Temp: "); Serial.print(TEMP_MIN); Serial.print("-"); Serial.println(TEMP_MAX);
  Serial.print("Turbidity Max: "); Serial.println(TURB_MAX);
}

void saveProfile(int profileNumber)
{
  if (profileNumber >= 0 && profileNumber <= 2)
  {
    EEPROM.write(PROFILE_ADDR, profileNumber);
    Serial.print("Profile saved: ");
    Serial.println(profileNumber);
  }
}