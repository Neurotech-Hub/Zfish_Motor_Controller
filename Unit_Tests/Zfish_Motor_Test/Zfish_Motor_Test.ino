/*
 * Zfish_Motor_Test
 *
 * Simple motor test (no potentiometer, no trigger input).
 *
 * Hardware:
 *   - Adafruit Feather
 *   - Adafruit DC Motor + Stepper FeatherWing (PID 2927) on I2C
 *   - DC motor connected to M1
 *
 * Behaviour:
 *   Repeats the following:
 *     1) Run motor FORWARD at fixed speed for RUN_TIME_MS
 *     2) Stop motor for STOP_TIME_MS
 */

#include <Wire.h>
#include <Adafruit_MotorShield.h>

// --- Test settings ------------------------------------------------------------
#define MOTOR_PORT     1       // M1
#define MOTOR_SPEED    180     // 0-255
#define RUN_TIME_MS    3000UL  // motor ON duration
#define STOP_TIME_MS   2000UL  // motor OFF duration

// --- Motor shield setup -------------------------------------------------------
Adafruit_MotorShield motorShield;  // default I2C address 0x60
Adafruit_DCMotor    *dcMotor = motorShield.getMotor(MOTOR_PORT);

// =============================================================================
void setup() {
  Serial.begin(115200);
  Serial.println("Zfish_Motor_Test initialising...");

  if (!motorShield.begin()) {
    Serial.println("ERROR: Motor shield not found. Check I2C wiring.");
    while (true) { delay(100); }
  }

  dcMotor->setSpeed(0);
  dcMotor->run(RELEASE);

  Serial.println("Ready. Starting motor test loop.");
}

// =============================================================================
void loop() {
  Serial.print("Motor ON, speed=");
  Serial.println(MOTOR_SPEED);
  dcMotor->setSpeed(MOTOR_SPEED);
  dcMotor->run(FORWARD);
  delay(RUN_TIME_MS);

  Serial.println("Motor OFF");
  dcMotor->run(RELEASE);
  dcMotor->setSpeed(0);
  delay(STOP_TIME_MS);
}
