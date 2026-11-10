Wireless Strain Gauge Node: Real-Time Structural Expansion Monitoring

Author: Kudaibergen Gainazarov
Project Goal: Monitor structural expansion, heat changes, and mechanical strain on bridges and building beams in real time using low-cost hardware.

Project Overview and Key Engineering Question

Structures expand and contract due to temperature changes and heavy loads, creating micro-cracks over time. Traditional wired systems are expensive and difficult to install.

The Key Research Question:
What bridge circuit excitation frequency minimizes thermal drift errors in resistive strain gauges?

The Answer:
Low-Frequency Pulsed DC (1 to 10 Hz) minimizes thermal drift best.

Why Continuous DC fails:
Continuous voltage causes Joule self-heating inside the strain gauge foil, creating a false temperature shift.

Why High-Frequency AC fails:
High frequencies add unwanted parasitic capacitance and noise in long wire connections.

Conclusion:
Pulsed DC turns the bridge on only during the reading moment. This stops self-heating, while a software algorithm removes any remaining room-temperature shift.

Hardware Architecture

Quarter-Bridge Strain Gauge: One 120 Ohm or 350 Ohm strain sensor attached to the metal beam, connected with 3 precision resistors to complete the Wheatstone bridge.

ADS1115 16-bit ADC: Reads microvolt and millivolt differential voltage outputs using its internal PGA amplifier.

Wireless Microcontroller: Controls bridge power gating, reads sensor data via I2C, and sends live measurements over Wi-Fi.

Temperature Sensor: Measures metal surface temperature for software thermal compensation.

Circuit Wiring

Metal Bar with Strain Gauge goes to Wheatstone Bridge.
Wheatstone Bridge connects to A0 and A1 inputs of ADS1115.
ADS1115 connects via I2C to Microcontroller.
Microcontroller sends data to Screen over Wi-Fi.

Software Implementation

The controller wakes up, turns on the bridge power for a few milliseconds, takes differential samples from the ADS1115, measures temperature, applies drift correction, and powers down the bridge to prevent heat build-up.

Formula for Strain: Strain = (4 * Vout) / (Gauge Factor * Vexcitation)
Formula for Thermal Compensation: Real Strain = Measured Strain - (Alpha * (Current Temperature - Baseline Temperature))

How to Setup and Run

Step 1: Glue the strain gauge onto a test metal bar. Connect the 3 bridge resistors and wire the differential outputs to A0 and A1 of the ADS1115.
Step 2: Install Adafruit ADS1X15 library in Arduino IDE.
Step 3: Open src/main.ino, set your Wi-Fi credentials, and upload to the board.
Step 4: Open Serial Monitor at 115200 baud rate to see real-time micro-strain and temperature values.

Video Demonstration
Link to Video Demo: Insert your YouTube or Google Drive link here.

References
Texas Instruments: ADS1115 16-Bit ADC Datasheet.
National Instruments: Fundamentals of Strain Gauge Measurements.
Micro-Measurements: Technical Note TN-504 on Thermal Drift and Self-Heating Control.
