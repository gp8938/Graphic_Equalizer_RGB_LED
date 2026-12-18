// Graphic Equalizer RGB LED - MSGEQ7 spectrum analyzer driving WS2811 LEDs
// Includes shared logic from logic.cpp for host-testability

#include <FastGPIO.h>
#include <FastLED.h>

#include "logic.cpp"

void setup() {
  FastLED.addLeds<WS2811, DATA_PIN, RGB>(leds, NUM_LEDS);
  FastGPIO::Pin<2>::setOutput(LOW);
}

void loop() {
  FastGPIO::Pin<2>::setOutput(HIGH);
  FastGPIO::Pin<2>::setOutput(LOW);

  for (byte j = 0; j <= 7; j++) {
    FastGPIO::Pin<4>::setOutput(LOW);
    delayMicroseconds(30);
    spectrumValue[j] = map(analogRead(analogPin), 20, 1023, 0, 255);
    FastGPIO::Pin<4>::setOutput(HIGH);
  }

  if (isBelowNoiseLevel()) {
    blank();
  } else {
    updateLEDs();
  }
}
