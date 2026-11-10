# Wireless Strain Gauge Node: Real-Time Structural Expansion Monitoring

**Author:** Kudaibergen Gainazarov  
**Project Goal:** Monitor structural expansion, heat changes, and mechanical strain on bridges and building beams in real time using low-cost hardware.

---

## 1. Project Overview & Key Engineering Question

Structures expand and contract due to temperature changes and heavy loads, creating micro-cracks over time. Traditional wired systems are expensive and difficult to install. 

### The Key Research Question:
> **"What bridge circuit excitation frequency minimizes thermal drift errors in resistive strain gauges?"**

### The Answer:
* **Low-Frequency Pulsed DC (1–10 Hz)** minimizes thermal drift best.
* **Why Continuous DC fails:** Continuous voltage causes Joule self-heating ($P = I^2 R$) inside the strain gauge foil, creating a false temperature shift.
* **Why High-Frequency AC fails:** High frequencies add unwanted parasitic capacitance and noise in long wire connections.
* **Conclusion:** Pulsed DC turns the bridge on only during the reading moment. This stops self-heating, while a software algorithm removes any remaining room-temperature shift.

---

## 2. Hardware Architecture

* **Quarter-Bridge Strain Gauge:** One 120Ω / 350Ω strain sensor attached to the metal beam, connected with 3 precision resistors to complete the Wheatstone bridge.
* **ADS1115 (16-bit ADC):** Reads microvolt/millivolt differential voltage outputs using its internal PGA amplifier.
* **Wireless Microcontroller:** Controls bridge power gating, reads sensor data via I2C, and sends live measurements over Wi-Fi.
* **DS18B20 / I2C Temp Sensor:** Measures metal surface temperature for software thermal compensation.

---
## 3. Circuit Wiring
<img width="1097" height="426" alt="image" src="https://github.com/user-attachments/assets/14fd405f-d164-4aec-a1a1-9d5bfe41e0ef" />
---

## 4. Software Implementation (C++ / Arduino)

The controller wakes up, turns on the bridge power for a few milliseconds, takes differential samples from the ADS1115, measures temperature, applies drift correction, and powers down the bridge to prevent heat build-up.

### Micro-Strain Calculation Formula:
$$\text{Strain } (\varepsilon) = \frac{4 \cdot V_{out}}{\text{GF} \cdot V_{ex}}$$

### Thermal Drift Compensation Formula:
$$\varepsilon_{real} = \varepsilon_{measured} - \left[ \alpha \cdot (T - T_0) \right]$$

---

## 5. How to Setup & Run

1. **Hardware Assembly:** Glue the strain gauge onto a test metal bar. Connect the 3 bridge resistors and wire the differential outputs to `A0` and `A1` of the ADS1115.
2. **Library Installation:** Install `Adafruit_ADS1X15` in the Arduino IDE.
3. **Upload Code:** Open `src/main.ino`, set your Wi-Fi credentials, and upload to the board.
4. **Data Monitoring:** Open Serial Monitor at 115200 baud to see real-time micro-strain and temperature values.

---

## 6. Video Demonstration

---

## 7. References
* **Similar Product:** [ADS1115 16-Bit ADC Datasheet](https://www.beanair.com/wireless-iot-daq-milli-voltage
sensors-faq.html).
* **Similar Product:** [Fundamentals of Strain Gauge Measurements (Quarter-Bridge Theory)](https://resensys.com/senspot-strain.html).
* **Sensor Installation Guide:** [Technical Note TN-504 (Thermal Drift & Self-Heating Control).](https://youtu.be/4B7-UZFfj1Y?si=XuAnztHvICQoOpef)
