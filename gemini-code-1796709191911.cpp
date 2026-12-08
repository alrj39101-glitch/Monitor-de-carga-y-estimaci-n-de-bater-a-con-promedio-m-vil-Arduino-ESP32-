// Filtered Battery Voltage & State-of-Charge Estimator
#include <Arduino.h>

const uint8_t PIN_VBAT = A1;
const float DIVIDER_RATIO = 4.0f; // Ajustar según divisor resistivo real
const float V_REF = 5.0f;
const float V_EMPTY = 10.5f;
const float V_FULL = 12.6f;

const uint8_t WINDOW_SIZE = 10;
float samples[WINDOW_SIZE] = {0};
uint8_t idx = 0;
bool filled = false;
unsigned long lastSampleMs = 0;

float readFilteredVoltage() {
  int raw = analogRead(PIN_VBAT);
  float vPin = (raw / 1023.0f) * V_REF;
  samples[idx] = vPin * DIVIDER_RATIO;
  idx = (idx + 1) % WINDOW_SIZE;
  if (idx == 0) filled = true;

  uint8_t count = filled ? WINDOW_SIZE : idx;
  if (count == 0) return 0.0f;

  float sum = 0.0f;
  for (uint8_t i = 0; i < count; i++) {
    sum += samples[i];
  }
  return sum / count;
}

int estimateSocPercent(float v) {
  float pct = ((v - V_EMPTY) / (V_FULL - V_EMPTY)) * 100.0f;
  return static_cast<int>(constrain(pct, 0.0f, 100.0f));
}

void setup() {
  Serial.begin(115200);
}

void loop() {
  unsigned long now = millis();
  if (now - lastSampleMs >= 200) {
    lastSampleMs = now;
    float vBat = readFilteredVoltage();
    int soc = estimateSocPercent(vBat);

    Serial.print("V_bat: ");
    Serial.print(vBat, 2);
    Serial.print(" V | SoC aprox: ");
    Serial.print(soc);
    Serial.println(" %");
  }
}