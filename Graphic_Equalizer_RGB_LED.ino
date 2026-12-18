// Graphic Equalizer RGB LED - MSGEQ7 spectrum analyzer driving WS2811 LEDs
// Includes shared logic from src/logic.cpp for host-testability

#include <FastGPIO.h>
#include <FastLED.h>

#include "src/logic.cpp"

void setup() {
  FastLED.addLeds<WS2811, DATA_PIN, RGB>(leds, NUM_LEDS);
  FastGPIO::Pin<STROBE_PIN>::setOutput(LOW);
  FastGPIO::Pin<RESET_PIN>::setOutput(LOW);
}

void loop() {
  // Reset MSGEQ7 - pulse RESET pin with delay
  FastGPIO::Pin<RESET_PIN>::setOutput(HIGH);
  delayMicroseconds(100);  // t_rh = 100us min per datasheet
  FastGPIO::Pin<RESET_PIN>::setOutput(LOW);
  delayMicroseconds(100);

  // Read 7 frequency bands + 1 extra
  for (byte j = 0; j <= 7; j++) {
    FastGPIO::Pin<STROBE_PIN>::setOutput(LOW);
    delayMicroseconds(36);  // t_so = 36us min per datasheet
    int raw = analogRead(ANALOG_PIN);
    // Clamp to valid range to avoid negative wrap-around in byte
    spectrumValue[j] = clamp_int(map(raw, 20, 1023, 0, 255), 0, 255);
    FastGPIO::Pin<STROBE_PIN>::setOutput(HIGH);
    delayMicroseconds(36);  // t_sh = 36us min per datasheet
  }

  if (isBelowNoiseLevel()) {
    blank();
  } else {
    updateLEDs();
  }
}
