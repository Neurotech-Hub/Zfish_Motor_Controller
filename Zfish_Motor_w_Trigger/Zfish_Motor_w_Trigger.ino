/*
 * Zfish_Motor_w_Trigger
 *
 * Hardware:
 *   - Adafruit Feather
 *   - Adafruit DC Motor + Stepper FeatherWing (PID 2927) on I2C
 *   - Potentiometer on A1 (speed control)
 *   - Trigger signal on D9 (active HIGH)
 *
 * Behaviour:
 *   When D9 goes HIGH the motor runs at the speed set by the
 *   potentiometer on A1 for exactly 6 seconds, then stops.
 *   A second trigger is ignored until the motor has finished
 *   its 6-second run.
 *
 * Library required:
 *   Adafruit Motor Shield V2 Library (install via Library Manager)
 */

#include <Wire.h>
#include <Adafruit_MotorShield.h>

// --- Pin definitions ---------------------------------------------------------
#define TRIGGER_PIN  9    // D9 – active HIGH trigger input
#define POT_PIN      A1   // Potentiometer for speed (0 – 1023)

// --- Motor run duration -------------------------------------------------------
#define RUN_DURATION_MS  6000UL   // 6 seconds

// --- Motor shield setup -------------------------------------------------------
Adafruit_MotorShield motorShield;          // default I2C address 0x60
Adafruit_DCMotor    *dcMotor = motorShield.getMotor(1);  // M1 port

// =============================================================================
void setup() {
  Serial.begin(15200);
  Serial.println("Zfish_Motor_w_Trigger initialising...");

  pinMode(TRIGGER_PIN, INPUT);  // External pull-down expected on D9.
                                 // Change to INPUT_PULLDOWN if your Feather
                                 // variant supports it and no external 
                                 // resistor is fitted.

  if (!motorShield.begin()) {
    Serial.println("ERROR: Motor shield not found. Check I2C wiring.");
    while (true) { delay(100); }   // halt – nothing to do without the shield
  }

  dcMotor->setSpeed(0);
  dcMotor->run(RELEASE);

  Serial.println("Ready. Waiting for trigger on D9.");
}

// =============================================================================
void loop() {
  // Read potentiometer and map to motor speed range 0-255
  int   potRaw   = analogRead(POT_PIN);
  uint8_t speed  = (uint8_t)map(potRaw, 0, 1023, 0, 255);

  // Wait for trigger
  if (digitalRead(TRIGGER_PIN) == HIGH) {
    Serial.print("Trigger detected. Speed=");
    Serial.print(speed);
    Serial.println(". Running motor for 6 seconds...");

    dcMotor->setSpeed(speed);
    dcMotor->run(FORWARD);

    delay(RUN_DURATION_MS);

    dcMotor->run(RELEASE);
    dcMotor->setSpeed(0);

    Serial.println("Motor stopped.");

    // Small debounce window so that a still-high trigger line
    // does not immediately re-fire another run.
    delay(200);
  }
}
