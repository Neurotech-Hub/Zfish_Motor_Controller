/*
 * Zfish_Motor_w_Trigger
 *
 * Hardware:
 *   - Adafruit Feather ESP32-S3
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
#include <Adafruit_NeoPixel.h>

// --- Pin definitions ---------------------------------------------------------
#define TRIGGER_PIN  9    // D9 – active HIGH trigger input
#define POT_PIN      A1   // Potentiometer for speed (0 – 1023)
#define BOOT_PIN     0    // BOOT button (active LOW on Feather)
#define NEOPIXEL_POWER_PIN 21
#define NEOPIXEL_PIN       33

// --- Neopixel colors ----------------------------------------------------------
#define COLOR_WAITING  0x0000FFUL   // Blue: trigger LOW
#define COLOR_ACTIVE   0x00FF00UL   // Green:  trigger HIGH

// --- Motor run duration -------------------------------------------------------
#define RUN_DURATION_MS  6000UL   // 6 seconds

// --- Motor shield setup -------------------------------------------------------
Adafruit_MotorShield motorShield;          // default I2C address 0x60
Adafruit_DCMotor    *dcMotor = motorShield.getMotor(1);  // M1 port
Adafruit_NeoPixel statusPixel(1, NEOPIXEL_PIN, NEO_GRB + NEO_KHZ800);

// --- Runtime state ------------------------------------------------------------
bool triggerRunActive = false;
bool prevTriggerHigh = false;
bool prevBootPressed = false;
unsigned long triggerRunStartMs = 0;

void setStatusColor(uint32_t color) {
  statusPixel.setPixelColor(0, color);
  statusPixel.show();
}

// =============================================================================
void setup() {
  Serial.begin(15200);
  Serial.println("Zfish_Motor_w_Trigger initialising...");

  pinMode(TRIGGER_PIN, INPUT_PULLDOWN);
  pinMode(BOOT_PIN, INPUT_PULLUP);
  pinMode(NEOPIXEL_POWER_PIN, OUTPUT);
  digitalWrite(NEOPIXEL_POWER_PIN, HIGH);

  statusPixel.begin();
  statusPixel.setBrightness(32);
  setStatusColor(COLOR_WAITING);

  if (!motorShield.begin()) {
    Serial.println("ERROR: Motor shield not found. Check I2C wiring.");
    while (true) { delay(100); }   // halt – nothing to do without the shield
  }

  dcMotor->setSpeed(0);
  dcMotor->run(RELEASE);

  Serial.println("Ready. Trigger on D9, BOOT press-hold for free run tuning.");
}

// =============================================================================
void loop() {
  // Read inputs each cycle so BOOT tuning remains responsive.
  int potRaw = analogRead(POT_PIN);
  uint8_t speed = (uint8_t)map(potRaw, 0, 1023, 0, 255);
  bool triggerHigh = (digitalRead(TRIGGER_PIN) == HIGH);
  bool bootPressed = (digitalRead(BOOT_PIN) == LOW);
  unsigned long nowMs = millis();

  // Neopixel status follows trigger state:
  // yellow while waiting (LOW), green while trigger is active (HIGH).
  setStatusColor(triggerHigh ? COLOR_ACTIVE : COLOR_WAITING);

  // Start one fixed-length run on trigger rising edge.
  if (!triggerRunActive && triggerHigh && !prevTriggerHigh) {
    triggerRunActive = true;
    triggerRunStartMs = nowMs;
    Serial.print("Trigger rising edge. Starting 6s run");
  }

  // End fixed-length trigger run after duration.
  if (triggerRunActive && (nowMs - triggerRunStartMs >= RUN_DURATION_MS)) {
    triggerRunActive = false;
    Serial.println("Trigger run complete.");
  }

  // BOOT press-hold enables free-run tuning at any time.
  if (bootPressed && !prevBootPressed) {
    Serial.println("BOOT pressed: free-run tuning enabled.");
  } else if (!bootPressed && prevBootPressed) {
    Serial.println("BOOT released: free-run tuning disabled.");
  }

  // Motor runs if either a trigger run is active or BOOT is held.
  if (triggerRunActive || bootPressed) {
    dcMotor->setSpeed(speed);   // live pot tuning while running
    dcMotor->run(FORWARD);
  } else {
    dcMotor->run(RELEASE);
    dcMotor->setSpeed(0);
  }

  prevTriggerHigh = triggerHigh;
  prevBootPressed = bootPressed;
}
