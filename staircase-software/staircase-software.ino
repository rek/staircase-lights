/*
 * Staircase Motion-Activated Lights
 *
 * Hardware:
 * - Arduino Nano (5V)
 * - PIR Motion Sensor (3V) on D2
 * - 5V Relay Module on D7
 * - LED lights (mains voltage, switched via relay)
 *
 * Behavior:
 * - Detects motion via PIR sensor
 * - Turns on lights when motion detected
 * - Keeps lights on for configurable duration
 * - Extends timeout if motion detected while lights are on
 *
 * Safety:
 * - Relay switches mains voltage - ensure proper isolation
 * - Relay defaults to OFF state on startup
 */

// ============================================================================
// CONFIGURATION
// ============================================================================

// Pin assignments
const int PIR_PIN = 2;        // PIR sensor data pin
const int RELAY_PIN = 7;      // Relay control pin
const int LED_PIN = 13;       // Built-in LED for status indication

// Timing configuration (all times in milliseconds)
const unsigned long LIGHT_ON_DURATION = 2000; // testing
// const unsigned long LIGHT_ON_DURATION = 60000;    // 60 seconds (1 minute)
const unsigned long PIR_SETTLE_TIME = 3000; // testing
// const unsigned long PIR_SETTLE_TIME = 30000;      // 30 seconds for PIR to stabilize
const unsigned long DEBOUNCE_DELAY = 50;          // 50ms debounce for PIR

// Relay configuration
// Set to HIGH if relay activates on HIGH signal, LOW if it activates on LOW
// Most relay modules use LOW to activate (active-low)
const bool RELAY_ACTIVE_STATE = HIGH;
const bool RELAY_INACTIVE_STATE = LOW;

// ============================================================================
// GLOBAL VARIABLES
// ============================================================================

bool lightsOn = false;                    // Current state of lights
unsigned long lightOnTime = 0;            // Timestamp when lights were turned on
unsigned long lastMotionTime = 0;         // Last time motion was detected
unsigned long lastPirRead = 0;            // Last time PIR was read (for debouncing)
int lastPirState = LOW;                   // Previous PIR state for edge detection
bool systemReady = false;                 // System ready after PIR settle time

// ============================================================================
// SETUP
// ============================================================================

void setup() {
  // Initialize serial communication for debugging
  Serial.begin(9600);
  Serial.println(F("================================="));
  Serial.println(F("Staircase Motion-Activated Lights"));
  Serial.println(F("================================="));

  // Configure pins
  pinMode(PIR_PIN, INPUT);
  pinMode(RELAY_PIN, OUTPUT);
  pinMode(LED_PIN, OUTPUT);

  // Ensure lights are OFF at startup (SAFETY)
  digitalWrite(RELAY_PIN, RELAY_INACTIVE_STATE);
  digitalWrite(LED_PIN, LOW);
  lightsOn = false;

  Serial.println(F("\nInitializing..."));
  Serial.print(F("PIR settle time: "));
  Serial.print(PIR_SETTLE_TIME / 1000);
  Serial.println(F(" seconds"));
  Serial.print(F("Light duration: "));
  Serial.print(LIGHT_ON_DURATION / 1000);
  Serial.println(F(" seconds"));

  // Wait for PIR sensor to settle
  Serial.println(F("\nWaiting for PIR sensor to stabilize..."));
  unsigned long startTime = millis();
  while (millis() - startTime < PIR_SETTLE_TIME) {
    // Blink LED during settle time
    if ((millis() / 500) % 2 == 0) {
      digitalWrite(LED_PIN, HIGH);
    } else {
      digitalWrite(LED_PIN, LOW);
    }

    // Print progress every 5 seconds
    if ((millis() - startTime) % 5000 < 10) {
      Serial.print(F("."));
    }
  }

  digitalWrite(LED_PIN, LOW);
  systemReady = true;

  Serial.println(F("\n\nSystem ready!"));
  Serial.println(F("Monitoring for motion...\n"));
}

// ============================================================================
// MAIN LOOP
// ============================================================================

void loop() {
  if (!systemReady) {
    return;  // Don't process anything until system is ready
  }

  // Read PIR sensor with debouncing
  unsigned long currentTime = millis();

  if (currentTime - lastPirRead >= DEBOUNCE_DELAY) {
    int pirState = digitalRead(PIR_PIN);
    lastPirRead = currentTime;

    // Detect rising edge (motion detected)
    if (pirState == HIGH && lastPirState == LOW) {
      lastMotionTime = currentTime;

      if (!lightsOn) {
        // Turn lights ON
        turnLightsOn();
      } else {
        // Extend the timeout
        lightOnTime = currentTime;
        Serial.println(F("Motion detected - timeout extended"));
      }
    }

    lastPirState = pirState;
  }

  // Check if it's time to turn lights OFF
  if (lightsOn) {
    if (currentTime - lightOnTime >= LIGHT_ON_DURATION) {
      turnLightsOff();
    }
  }

  // Small delay to prevent excessive CPU usage
  delay(10);
}

// ============================================================================
// HELPER FUNCTIONS
// ============================================================================

void turnLightsOn() {
  digitalWrite(RELAY_PIN, RELAY_ACTIVE_STATE);
  digitalWrite(LED_PIN, HIGH);
  lightsOn = true;
  lightOnTime = millis();

  Serial.println(F(">>> LIGHTS ON <<<"));
  Serial.print(F("Will turn off in "));
  Serial.print(LIGHT_ON_DURATION / 1000);
  Serial.println(F(" seconds"));
}

void turnLightsOff() {
  digitalWrite(RELAY_PIN, RELAY_INACTIVE_STATE);
  digitalWrite(LED_PIN, LOW);
  lightsOn = false;

  Serial.println(F(">>> LIGHTS OFF <<<"));
  Serial.println(F("Monitoring for motion..."));
}

// ============================================================================
// DEBUG FUNCTIONS
// ============================================================================

// Uncomment the following function and call it from loop() for detailed debugging
/*
void debugStatus() {
  static unsigned long lastDebug = 0;
  unsigned long currentTime = millis();

  if (currentTime - lastDebug >= 2000) {  // Print every 2 seconds
    lastDebug = currentTime;

    Serial.print(F("PIR: "));
    Serial.print(digitalRead(PIR_PIN) ? "HIGH" : "LOW");
    Serial.print(F(" | Lights: "));
    Serial.print(lightsOn ? "ON" : "OFF");

    if (lightsOn) {
      unsigned long timeLeft = LIGHT_ON_DURATION - (currentTime - lightOnTime);
      Serial.print(F(" | Time left: "));
      Serial.print(timeLeft / 1000);
      Serial.print(F("s"));
    }

    Serial.println();
  }
}
*/
