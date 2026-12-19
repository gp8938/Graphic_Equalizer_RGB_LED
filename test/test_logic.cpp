#include <cassert>
#include <cstdio>

// Stubs first (before logic.cpp which includes Arduino.h etc.)
#include "stubs/Arduino.h"
#include "stubs/FastGPIO.h"
#include "stubs/FastLED.h"

// Now include the shared logic
#include "../src/logic.h"

void test_isBelowNoiseLevel() {
  // Noise check considers all seven MSGEQ7 frequency bands with a threshold of 17.
  for (int i = 0; i < 8; ++i) spectrumValue[i] = 0;
  assert(isBelowNoiseLevel());

  spectrumValue[5] = 17;
  assert(isBelowNoiseLevel());

  spectrumValue[5] = 18;
  assert(!isBelowNoiseLevel());

  // The seventh frequency band contributes to the final LED segment and must wake it.
  spectrumValue[5] = 0;
  spectrumValue[6] = 18;
  assert(!isBelowNoiseLevel());

  // The eighth read is outside the seven MSGEQ7 frequency bands.
  spectrumValue[6] = 0;
  spectrumValue[7] = 255;
  assert(isBelowNoiseLevel());

  std::printf("isBelowNoiseLevel tests passed\n");
}

void test_blank() {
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
  std::printf("blank tests passed\n");
}

void test_updateLEDs_bounds() {
  // updateLEDs should not write past end of leds[] (max index 38)
  for (int i = 0; i < 8; ++i) spectrumValue[i] = 128;
  int showsBefore = FastLED.showCalls;
  updateLEDs();
  // A frame is flushed once after all LED segments have been updated.
  assert(FastLED.showCalls == showsBefore + 1);
  std::printf("updateLEDs bounds tests passed\n");
}

void test_updateLEDs_publishes_one_complete_frame() {
  // Do not flush partially updated bands; one call publishes a complete frame.
  for (int i = 0; i < 8; ++i) spectrumValue[i] = static_cast<byte>(i * 30);
  const int showsBefore = FastLED.showCalls;
  updateLEDs();
  assert(FastLED.showCalls == showsBefore + 1);
  std::printf("single-frame update tests passed\n");
}

void test_sine_bounds() {
  // lead_dot should stay within 0..NUM_LEDS-1
  lead_dot = 0;
  sine();
  assert(lead_dot >= 0 && lead_dot < NUM_LEDS);
  std::printf("sine bounds tests passed\n");
}

void test_map_clamping() {
  // Test that clamp_int prevents negative wrap-around
  int raw_low = -100;  // analogRead can't return this, but map could
  int mapped = clamp_int(map(raw_low, 20, 1023, 0, 255), 0, 255);
  assert(mapped == 0);

  int raw_high = 2000;
  mapped = clamp_int(map(raw_high, 20, 1023, 0, 255), 0, 255);
  assert(mapped == 255);

  std::printf("map clamping tests passed\n");
}

int main() {
  test_isBelowNoiseLevel();
  test_blank();
  test_updateLEDs_bounds();
  test_updateLEDs_publishes_one_complete_frame();
  test_sine_bounds();
  test_map_clamping();
  std::printf("\nAll host-side logic tests passed\n");
  return 0;
}
