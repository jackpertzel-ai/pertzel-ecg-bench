#include <Arduino.h>
constexpr uint8_t adcPin = 4;

void setup() {
  Serial.begin(115200);
  analogReadResolution(12);
  analogSetPinAttenuation(adcPin, ADC_11db);
}

void loop() {
  Serial.print(analogReadMilliVolts(adcPin));
  Serial.println(" mV at GPIO4");
  delay(100);
}
