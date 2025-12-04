#include <OneWire.h>
#include <DallasTemperature.h>
#include <Wire.h>
#include <Wire.h>
#include <PulseSensorPlayground.h>
#include "MAX30100_PulseOximeter.h"

int Threshold = 550; 
#define REPORTING_PERIOD_MS     1000
uint32_t tsLastReport = 0;
#define ONE_WIRE_BUS 5
const int PulseWire = 0;   
int myBPM=0;

PulseOximeter pox;
OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature sensors(&oneWire);
PulseSensorPlayground pulseSensor;

const int MPU_addr = 0x68;
float ax = 0, ay = 0, az = 0;
boolean fallDetected = false;
int Amp = 0;
int16_t AcX, AcY, AcZ;

void setup()
{
 
  Serial.begin(9600);
  sensors.begin();
  //pulse_init();
  Wire.begin();
  Wire.beginTransmission(MPU_addr);
  Wire.write(0x6B);
  Wire.write(0);
  Wire.endTransmission(true);

  pulseSensor.analogInput(PulseWire);   
  pulseSensor.setThreshold(Threshold);
  pulseSensor.begin();

}

void loop()
{
  
 /*pox.update();
    if (millis() - tsLastReport > REPORTING_PERIOD_MS) {
        Serial.print("Heart rate:");
        Serial.print(pox.getHeartRate());
        Serial.print("bpm / SpO2:");
        Serial.print(pox.getSpO2());
        Serial.println("%");
        tsLastReport = millis();
    } */
{
    Serial.print(temperature());
    Serial.print(" ");
    Serial.print(checkFall());
    Serial.print(" ");
    if (pulseSensor.sawStartOfBeat())myBPM=pulseSensor.getBeatsPerMinute();
    Serial.print(myBPM); 
    Serial.print("\n");
}

}

float temperature()
{ 
  sensors.requestTemperatures(); 
  float tempC = sensors.getTempCByIndex(0);
  return tempC;
}

void mpu_read() {
  Wire.beginTransmission(MPU_addr);
  Wire.write(0x3B);
  Wire.endTransmission(false);
  Wire.requestFrom(MPU_addr, 6, true);
  AcX = Wire.read() << 8 | Wire.read();
  AcY = Wire.read() << 8 | Wire.read();
  AcZ = Wire.read() << 8 | Wire.read();
}

int calculateAmplitude() {
  mpu_read();
  ax = (AcX - 2050) / 16384.00;
  ay = (AcY - 77) / 16384.00;
  az = (AcZ - 1947) / 16384.00;
  float Raw_Amp = pow(pow(ax, 2) + pow(ay, 2) + pow(az, 2), 0.5);
  Amp = Raw_Amp * 10;
  return Amp;
}

bool checkFall() {
   if (calculateAmplitude() >= 15) {if (!fallDetected){ fallDetected = true; return true;}}
   else  {fallDetected=false; return 0;}
 
}

/*void pulse_init() {
    if (!pox.begin()) {
        Serial.println("FAILED");
        for(;;);
    } else 
        Serial.println("SUCCESS");
    pox.setIRLedCurrent(MAX30100_LED_CURR_7_6MA);
}*/