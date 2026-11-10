#include <Wire.h>
#include <Adafruit_ADS1X15.h>

#define BRIDGE_POWER_PIN 5
Adafruit_ADS1115 ads;

const float VEX = 3.3;
const float GF = 2.0;
const float ALPHA_DRIFT = 1.5;
const float T0 = 25.0;

void setup() {
  Serial.begin(115200);
  pinMode(BRIDGE_POWER_PIN, OUTPUT);
  digitalWrite(BRIDGE_POWER_PIN, LOW);

  if (!ads.begin()) {
    Serial.println("Error: Could not find ADS1115 ADC chip!");
    while (1);
  }

  ads.setGain(GAIN_SIXTEEN);
  Serial.println("Wireless Strain Gauge Node initialized successfully.");
}

float getRawStrain() {
  digitalWrite(BRIDGE_POWER_PIN, HIGH);
  delay(10);

  int16_t rawADC = ads.readADC_Differential_0_1();
  float vout = ads.computeVolts(rawADC);

  digitalWrite(BRIDGE_POWER_PIN, LOW);

  float rawStrain = (4.0 * vout) / (GF * VEX) * 1e6;
  return rawStrain;
}

float applyThermalCompensation(float rawStrain, float currentTemp) {
  float thermalError = ALPHA_DRIFT * (currentTemp - T0);
  float correctedStrain = rawStrain - thermalError;
  return correctedStrain;
}

void loop() {
  float currentTemp = 25.5;
  float rawStrain = getRawStrain();
  float realStrain = applyThermalCompensation(rawStrain, currentTemp);

  Serial.print("Raw Strain: ");
  Serial.print(rawStrain);
  Serial.print(" uE | Temp: ");
  Serial.print(currentTemp);
  Serial.print(" C | Corrected Strain: ");
  Serial.print(realStrain);
  Serial.println(" uE");

  delay(1000);
}
