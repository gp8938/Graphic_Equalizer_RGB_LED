#ifndef TEST_STUB_FASTLED_H
#define TEST_STUB_FASTLED_H

#include <stdint.h>

#define WS2811 0
#define RGB 0

struct CRGB {
  uint8_t r;
  uint8_t g;
  uint8_t b;

  constexpr CRGB(uint8_t red = 0, uint8_t green = 0, uint8_t blue = 0)
      : r(red), g(green), b(blue) {}

  void nscale8_video(uint8_t scale) {
    r = static_cast<uint8_t>((static_cast<uint16_t>(r) * scale) >> 8);
    g = static_cast<uint8_t>((static_cast<uint16_t>(g) * scale) >> 8);
    b = static_cast<uint8_t>((static_cast<uint16_t>(b) * scale) >> 8);
  }

  static const CRGB Gold;
  static const CRGB Blue;
  static const CRGB Red;
  static const CRGB Green;
  static const CRGB Purple;
  static const CRGB Yellow;
  static const CRGB Black;
};

// Define static members
const CRGB CRGB::Gold = CRGB(255, 215, 0);
const CRGB CRGB::Blue = CRGB(0, 0, 255);
const CRGB CRGB::Red = CRGB(255, 0, 0);
const CRGB CRGB::Green = CRGB(0, 255, 0);
const CRGB CRGB::Purple = CRGB(128, 0, 128);
const CRGB CRGB::Yellow = CRGB(255, 255, 0);
const CRGB CRGB::Black = CRGB(0, 0, 0);

struct FastLEDClass {
  int showCalls = 0;

  template <int CHIPSET, int DATA_PIN, int COLOR_ORDER>
  void addLeds(CRGB*, int) {}

  void show() { ++showCalls; }
};

inline FastLEDClass FastLED;

inline uint8_t beatsin8(uint8_t, uint8_t low, uint8_t high) { return low; }

inline void fadeToBlackBy(CRGB* leds, int count, uint8_t amount) {
  for (int i = 0; i < count; ++i) {
    leds[i].nscale8_video(static_cast<uint8_t>(255 - amount));
  }
}

#define EVERY_N_MILLISECONDS(ms) for (int _every_once = 0; _every_once == 0; _every_once = 1)

#endif
