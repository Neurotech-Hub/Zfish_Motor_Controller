# Zfish Motor Controller with Trigger

This project provides a hardware and software solution to control a DC motor for zebrafish experiments. The motor is triggered via a 5V TTL pulse (e.g., from a BNC connection) and runs for exactly 6 seconds at a variable speed controlled by a potentiometer.

## Bill of Materials (BoM)
- **Control Board:** Adafruit Feather
- **Motor Driver:** Adafruit DC Motor + Stepper FeatherWing (PID 2927)
- **Motor:** 7.2V DC motor
- **Power Supply:** 7.5V DC power supply
- **Voltage Regulator:** 5V regulator
- **Trigger Input:** BNC connector
- **Speed Control:** Potentiometer
- **Resistors:** 10kΩ and 20kΩ resistors (used as a voltage divider)

## Wiring Instructions

1. **Power Routing:**
   - The **7.5V power supply** provides power to the Adafruit DC Motor FeatherWing.
   - The same 7.5V supply is routed through the **5V voltage regulator**.
   - The output of the 5V regulator is connected to the **BAT pin** on the Adafruit Feather to power the control board.

2. **Motor Connection:**
   - Connect the 7.2V DC motor to the **M1 port** on the Adafruit DC Motor FeatherWing.

3. **Trigger Input (BNC):**
   - The incoming trigger is a 5V TTL pulse. Since the Adafruit Feather operates at 3.3V logic, a voltage divider is required.
   - Build a voltage divider using the **10kΩ and 20kΩ resistors** to step down the 5V pulse to ~3.3V.
   - Connect the stepped-down 3.3V signal to pin **D9** (`TRIGGER_PIN`) on the Feather.

4. **Speed Control (Potentiometer):**
   - Connect the potentiometer to provide an analog voltage to pin **A1** (`POT_PIN`) on the Feather. 
   - Connect the other two legs of the potentiometer to 3.3V and GND on the Feather.

## Software Behaviour

- The Feather constantly reads the potentiometer on pin `A1` to map the motor speed (from 0 to 255).
- When a HIGH trigger is detected on pin `D9`, the motor starts running at the configured speed.
- The motor runs for exactly **6 seconds**, then stops.
- While the motor is running, any additional triggers are ignored until the 6-second run is complete.

## Dependencies

You need to install the following library in the Arduino IDE (via the Library Manager) before compiling the code:
- **Adafruit Motor Shield V2 Library**
