#ifndef TEST_STUB_FASTLED_H
#define TEST_STUB_FASTLED_H

#include <cstdint>
#include <vector>

#define WS2811 1
#define RGB 2

struct CRGB {
  std::uint8_t r;
  std::uint8_t g;
  std::uint8_t b;

  constexpr CRGB(std::uint8_t red = 0, std::uint8_t green = 0,
                 std::uint8_t blue = 0)
      : r(red), g(green), b(blue) {}

  void nscale8_video(std::uint8_t scale) {
    r = scale8Video(r, scale);
    g = scale8Video(g, scale);
    b = scale8Video(b, scale);
  }

  static const CRGB Gold;
  static const CRGB Blue;
  static const CRGB Red;
  static const CRGB Green;
  static const CRGB Purple;
  static const CRGB Yellow;
  static const CRGB Black;

 private:
  static std::uint8_t scale8Video(std::uint8_t value, std::uint8_t scale) {
    const std::uint16_t scaled =
        (static_cast<std::uint16_t>(value) * scale) >> 8;
    return static_cast<std::uint8_t>(scaled + ((value != 0 && scale != 0) ? 1 : 0));
  }
};

const CRGB CRGB::Gold = CRGB(255, 215, 0);
const CRGB CRGB::Blue = CRGB(0, 0, 255);
const CRGB CRGB::Red = CRGB(255, 0, 0);
const CRGB CRGB::Green = CRGB(0, 255, 0);
const CRGB CRGB::Purple = CRGB(128, 0, 128);
const CRGB CRGB::Yellow = CRGB(255, 255, 0);
const CRGB CRGB::Black = CRGB(0, 0, 0);

struct SimulatedLedFrame {
  std::vector<CRGB> leds;
  std::uint64_t atMicroseconds;
};

struct FastLEDClass {
  int showCalls = 0;
  int registeredCount = 0;
  int registeredDataPin = -1;
  int registeredChipset = -1;
  int registeredColorOrder = -1;
  CRGB* registeredLeds = nullptr;
  std::vector<SimulatedLedFrame> frames;

  template <int CHIPSET, int DATA_PIN, int COLOR_ORDER>
  FastLEDClass& addLeds(CRGB* leds, int count) {
    registeredChipset = CHIPSET;
    registeredDataPin = DATA_PIN;
    registeredColorOrder = COLOR_ORDER;
    registeredLeds = leds;
    registeredCount = count;
    return *this;
  }

  void show() {
    ++showCalls;
    if (registeredLeds == nullptr || registeredCount <= 0) {
      return;
    }
    frames.push_back({std::vector<CRGB>(registeredLeds,
                                        registeredLeds + registeredCount),
                      currentMicroseconds()});
  }

  void reset() {
    showCalls = 0;
    registeredCount = 0;
    registeredDataPin = -1;
    registeredChipset = -1;
    registeredColorOrder = -1;
    registeredLeds = nullptr;
    frames.clear();
  }

 private:
  static std::uint64_t currentMicroseconds() {
    return ArduinoTest::elapsedMicroseconds;
  }
};

inline FastLEDClass FastLED;

inline std::uint8_t beatsin8(std::uint8_t, std::uint8_t low, std::uint8_t) {
  return low;
}

inline void fadeToBlackBy(CRGB* leds, int count, std::uint8_t amount) {
  for (int i = 0; i < count; ++i) {
    leds[i].nscale8_video(static_cast<std::uint8_t>(255 - amount));
  }
}

#define EVERY_N_MILLISECONDS(ms) for (int _every_once = 0; _every_once == 0; _every_once = 1)

#endif
