#pragma once

#include <algorithm>
#include <array>
#include <cstdint>
#include <vector>

#include "stubs/Arduino.h"
#include "stubs/FastGPIO.h"
#include "stubs/FastLED.h"

// Host-only wrapper that feeds virtual MSGEQ7 ADC samples into the real sketch.
// The sketch's setup() and loop() remain the system under test.
class FirmwareSimulator {
 public:
  FirmwareSimulator() { reset(); }

  void reset() {
    ArduinoTest::reset();
    FastGPIOTest::reset();
    FastLED.reset();
    std::fill(std::begin(spectrumValue), std::end(spectrumValue), 0);
    std::fill(std::begin(leds), std::end(leds), CRGB::Black);
    lead_dot = 0;
    initialized_ = false;
  }

  void initialize() {
    setup();
    initialized_ = true;
  }

  void runRawFrame(const std::array<int, 8>& adcValues) {
    if (!initialized_) {
      initialize();
    }
    ArduinoTest::queueAnalogValues(
        std::vector<int>(adcValues.begin(), adcValues.end()));
    loop();
  }

  void runBandFrame(const std::array<std::uint8_t, 7>& levels,
                    std::uint8_t extraSample = 0) {
    std::array<int, 8> adcValues{};
    for (std::size_t i = 0; i < levels.size(); ++i) {
      adcValues[i] = adcForLevel(levels[i]);
    }
    adcValues[7] = adcForLevel(extraSample);
    runRawFrame(adcValues);
  }

  static int adcForLevel(std::uint8_t level) {
    // Ceil to the first ADC code that maps back to this exact byte level.
    return 20 + static_cast<int>(
                    (static_cast<unsigned int>(level) * (1023 - 20) + 254) /
                    255);
  }

 private:
  bool initialized_ = false;
};
