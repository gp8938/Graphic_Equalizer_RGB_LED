#include <cassert>
#include <cstdio>

// Stubs first (before logic.cpp which includes Arduino.h etc.)
#include "stubs/Arduino.h"
#include "stubs/FastGPIO.h"
#include "stubs/FastLED.h"

// Now include the shared logic
#include "../logic.cpp"

int main() {
  // Noise check considers only the first six bands and a threshold of 17.
  for (int i = 0; i < 8; ++i) {
    spectrumValue[i] = 0;
  }
  assert(isBelowNoiseLevel());

  spectrumValue[5] = 17;
  assert(isBelowNoiseLevel());

  spectrumValue[5] = 18;
  assert(!isBelowNoiseLevel());

  // Band 6 is deliberately ignored by the noise check.
  spectrumValue[5] = 0;
  spectrumValue[6] = 255;
  assert(isBelowNoiseLevel());

  // blank() clears every LED and pushes a frame.
  for (int i = 0; i < NUM_LEDS; ++i) {
    leds[i] = CRGB::Red;
  }
  int showsBefore = FastLED.showCalls;
  blank();
  for (int i = 0; i < NUM_LEDS; ++i) {
    assert(leds[i].r == 0 && leds[i].g == 0 && leds[i].b == 0);
  }
  assert(FastLED.showCalls == showsBefore + 1);

  std::printf("host-side logic tests passed\n");
  return 0;
}
