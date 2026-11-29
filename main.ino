const int EXCITATION_PIN = 5;
const int STRAIN_PIN = A0;
const int TEMP_PIN = A1;

const float GAUGE_FACTOR = 2.0;
const float BASELINE_TEMP = 25.0;
const float THERMAL_COEFF = 1.5;

void setup() {
  Serial.begin(9600);
  pinMode(EXCITATION_PIN, OUTPUT);
  digitalWrite(EXCITATION_PIN, LOW);

  Serial.println("Wireless Strain Gauge Node - Tinkercad Simulation");
  Serial.println("Rotate Potentiometer for strain, change TMP36 for temperature.");
  Serial.println("----------------------------------------------------------------");
}

float readTemperatureC() {
  int rawTemp = analogRead(TEMP_PIN);
  float voltage = rawTemp * (5.0 / 1023.0);
  float tempC = (voltage - 0.5) * 100.0;
  return tempC;
}

float readStrainMicro() {
  digitalWrite(EXCITATION_PIN, HIGH);
  delay(10);

  int rawStrain = analogRead(STRAIN_PIN);
  float voltage = rawStrain * (5.0 / 1023.0);

  digitalWrite(EXCITATION_PIN, LOW);

  float centeredVoltage = voltage - 2.5;
  float microStrain = (centeredVoltage / (GAUGE_FACTOR * 5.0)) * 1000000.0;
  return microStrain;
}

void loop() {
  float tempC = readTemperatureC();
  float measuredStrain = readStrainMicro();

  float thermalDrift = THERMAL_COEFF * (tempC - BASELINE_TEMP);
  float compensatedStrain = measuredStrain - thermalDrift;

  Serial.print("Temp: ");
  Serial.print(tempC, 1);
  Serial.print(" C | ");

  Serial.print("Measured Strain: ");
  Serial.print(measuredStrain, 1);
  Serial.print(" uE | ");

  Serial.print("Thermal Drift: ");
  Serial.print(thermalDrift, 1);
  Serial.print(" uE | ");

  Serial.print("Compensated Strain: ");
  Serial.print(compensatedStrain, 1);
  Serial.println(" uE");

  delay(1000);
}
