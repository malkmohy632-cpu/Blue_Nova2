//Temperature sensor (DS18B20) range: (-50,125) , used libraries: (dallas temperature library, ONE WIRE), resistance 4.7 k ohm (vcc-5v, gnd-gnd, data-2, dQ-R-vcc)
// vertical water level sensor, (vcc-3, gnd-gnd)
//turbidity sensor, (vcc-5v, gnd-gnd, signal-a1)546454ء87

#include <OneWire.h>
#include <DallasTemperature.h>
#include <EEPROM.h>

// PIN DEFINITIONS

#define ONE_WIRE_BUS 2           
const int IN1 = 8;       // Pin 8
const int IN2 = 9;       // Pin 9
const int ENA = 10;      // Pin 10 (PWM)
const int fan=11;         
const int FLOAT_SENSOR_PIN = 3;  
const int TURBIDITY_PIN = A1;    
const int OXYGEN_PIN = 6;        // Oxygen pump
const int WATER_PUMP_PIN = 7;    // Water pump
const int FILTER_PIN = 4;        // filter
const int PROFILE_ADDR = 0;
// GLOBAL VARIABLES
float TEMP_MIN = 24.0;
float TEMP_MAX = 26.0;
float TURB_MAX = 15.0;
float WATER_LEVEL_MIN = 18.0;


OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature sensors(&oneWire);
DeviceAddress insideThermometer;

// FUNCTION PROTOTYPES

void loadProfileFromEEPROM();
float readTemperature();
float readWaterLevel();
float readTurbidity();
void controlTemperature(float temp);
void controlWaterLevel(bool isWaterLow);
void controlTurbidity(float turb);
void controlOxygen(float temp);
void printAllReadings(float temp, bool isWaterLow, float turb);


void setup(void)
{
  Serial.begin(9600);
  Serial.println("          BLUE NOVA ");
  Serial.println("========================================");
  
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(ENA, OUTPUT);
  pinMode(fan, OUTPUT);
  pinMode(OXYGEN_PIN, OUTPUT);
  pinMode(WATER_PUMP_PIN, OUTPUT);
  pinMode(FILTER_PIN, OUTPUT);

  
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  analogWrite(ENA, 0); 
  digitalWrite(OXYGEN_PIN, LOW);
  digitalWrite(WATER_PUMP_PIN, LOW);
  digitalWrite(FILTER_PIN, LOW);

  
  pinMode(FLOAT_SENSOR_PIN, INPUT_PULLUP);
  analogWrite(ENA, 200); 
  sensors.begin();
  if (!sensors.getAddress(insideThermometer, 0))
  {
    Serial.println("ERROR: Unable to find Temperature Sensor!");
  }
  sensors.setResolution(insideThermometer, 9);

  loadProfileFromEEPROM();
  
  Serial.println("System Ready");
  Serial.println("========================================");
  delay(5000);
}

// LOOP

void loop(void)
{
  float temperature = readTemperature();
  float waterLevel = readWaterLevel();
  float turbidity = readTurbidity();
  
  bool isWaterLow = (waterLevel == 0);
  
  printAllReadings(temperature, isWaterLow, turbidity);
  
  controlTemperature(temperature);
  controlWaterLevel(isWaterLow);
  controlTurbidity(turbidity);
  controlOxygen(temperature);
  
  Serial.println("..............................................................................");
  delay(6000);
  
}