# Wireless Strain Gauge Node: Real-Time Structural Expansion Monitoring

**Author:** Kudaibergen Gainazarov  
**Project Goal:** Monitor structural expansion, temperature changes, and mechanical strain on bridges and structural beams in real time using low-cost hardware and thermal drift compensation.

## 1. Project Overview & Key Engineering Question
Structures expand and contract due to ambient temperature changes and mechanical loads, which can cause fatigue and micro-cracks over time. Traditional wired monitoring systems are often expensive and complex to install.

**Key Research Question:**  
*"What bridge circuit excitation frequency minimizes thermal drift errors in resistive strain gauges?"*

**Summary of Findings:**
- **Low-Frequency Pulsed DC (1–10 Hz)** best minimizes thermal drift in practice.
- **Why Continuous DC has drawbacks:** Constant voltage causes Joule self-heating ($P = I^2 R$) in the resistive element, creating a false thermal offset.
- **Why High-Frequency AC has drawbacks:** High frequencies introduce parasitic capacitance, phase shifts, and signal noise over longer cable runs.
- **Approach:** Pulsed excitation powers the sensing path only during sampling to reduce self-heating, while a software model compensates for temperature shifts relative to a baseline temperature ($25\,^\circ\text{C}$).

## 2. Hardware Architecture & Simulation Setup
- **Current Tinkercad Simulation:** Built around an **Arduino Uno R3**, using a **Potentiometer** to simulate bridge/strain signal variations, a **TMP36** sensor to simulate temperature changes, and an **LED (with a 220 Ω resistor)** on digital pin `5` to visualize pulsed excitation.
- **Target / Full Hardware Concept:** A quarter-bridge strain gauge ($120\,\Omega$ / $350\,\Omega$) with precision bridge resistors, a 16-bit **ADS1115** ADC for differential measurement, a temperature sensor, and a wireless microcontroller for remote telemetry.

## 3. Circuit Wiring
- **Potentiometer (Strain simulation):** Left pin to `GND`, right pin to `5V`, middle (wiper) pin to `A0`.
- **TMP36 Temperature Sensor:** Left pin to `5V`, right pin to `GND`, middle pin to `A1`.
- **Status / Excitation Indicator LED:** Digital pin `5` -> `220 Ω` resistor -> LED Anode (`+`), LED Cathode (`-`) -> `GND`.
- **Schematic Image:** See wiring screenshot in `media/` (e.g., `media/circuit.png`).

## 4. Software Implementation (C++ / Arduino)
The controller runs at `9600` baud, triggers a brief pulse on pin `5` before reading the strain input (`A0`), reads temperature from `A1`, calculates microstrain ($\mu\varepsilon$) and thermal drift, and prints compensated strain to the Serial Monitor.

- **Micro-Strain Formula:**
  $$\text{Strain } (\mu\varepsilon) = \frac{4 \cdot V_{\text{out}}}{\text{GF} \cdot V_{\text{ex}}} \times 10^6$$
- **Thermal Drift Compensation Formula:**
  $$\varepsilon_{\text{compensated}} = \varepsilon_{\text{measured}} - \alpha \cdot (T - T_0)$$

The full simulation sketch is located in `main.ino`.

## 5. How to Setup & Run
1. Open the circuit in **Tinkercad Circuits** (or recreate the wiring above).
2. Paste or open the code from `main.ino` in the code editor.
3. Click **Start Simulation** and open the **Serial Monitor** at **9600 baud**.
4. Adjust the **Potentiometer** and **TMP36** temperature slider to observe live `Temp`, `Measured Strain`, `Thermal Drift`, and `Compensated Strain` values.

## 6. Video Demonstration
- **Demo Video Link:** `[Add your YouTube or Google Drive link here]` (2–5 minutes showing circuit operation, pulsed indicator, and Serial Monitor updates).

## 7. References
- [BeanAir — Millivolt & Strain Telemetry FAQ](https://www.beanair.com/wireless-iot-daq-milli-voltage-sensors-faq.html)
- Fundamentals of Wheatstone Bridge & Quarter-Bridge Strain Gauge Theory
- Application Notes on Strain Gauge Self-Heating & Thermal Drift Compensation
