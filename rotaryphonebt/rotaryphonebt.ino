#include <BleKeyboard.h>

// Use non-strapping, non-flash GPIOs on ESP32.
const byte DIAL_ACTIVE_PIN = 16; // Rotary dial active switch
const byte PULSE_PIN = 26;       // Rotary pulse output
const byte BUZZER_PIN = 27;      // Optional buzzer

BleKeyboard bleKeyboard("Rotary Phone", "Lorenzo", 100);

int pulseCount = 0;
bool dialing = false;
bool pulseInProgress = false;
unsigned long pulseStartTime = 0;
unsigned long lastPulseTime = 0;

unsigned long digitTimeout = 150;     // ms
unsigned long minPulseLength = 10;     // ms
unsigned long debounceDelay = 20;      // ms

void sendDigit(int digit) {
  char key = '0' + digit;

  Serial.print("Key typed: ");
  Serial.println(key);

  if (bleKeyboard.isConnected()) {
    bleKeyboard.print(key);
  }

  tone(BUZZER_PIN, 1000);
  delay(100);
  noTone(BUZZER_PIN);
}

void setup() {
  Serial.begin(115200);
  delay(250);
  Serial.println("Booting rotary phone BLE keyboard");

  pinMode(DIAL_ACTIVE_PIN, INPUT_PULLUP);
  pinMode(PULSE_PIN, INPUT_PULLUP);
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);
  bleKeyboard.begin();
  Serial.println("BLE keyboard started");
}

void loop() {
  bool dialActive = digitalRead(DIAL_ACTIVE_PIN) == LOW;
  unsigned long now = millis();

  if (dialActive && !dialing) {
    dialing = true;
    pulseCount = 0;
    pulseInProgress = false;
  }

  if (dialing) {
    bool pulseLine = digitalRead(PULSE_PIN) == LOW;

    if (pulseLine && !pulseInProgress) {
      pulseStartTime = now;
      pulseInProgress = true;
    }

    if (!pulseLine && pulseInProgress) {
      unsigned long pulseDuration = now - pulseStartTime;
      pulseInProgress = false;

      if (pulseDuration >= minPulseLength) {
        pulseCount++;
        lastPulseTime = now;
        delay(debounceDelay);
      }
    }

    if ((now - lastPulseTime > digitTimeout) && pulseCount > 0) {
      int digit = (pulseCount == 10) ? 0 : pulseCount;
      sendDigit(digit);

      pulseCount = 0;
      dialing = false;
    }
  }
}
