#include <algorithm>
#include <array>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <string>

#include "stubs/Arduino.h"
#include "stubs/FastGPIO.h"
#include "stubs/FastLED.h"
#include "../Graphic_Equalizer_RGB_LED.ino"
#include "simulator.hpp"

namespace {
bool parseLevel(const char* text, std::uint8_t* out) {
  char* end = nullptr;
  const long value = std::strtol(text, &end, 10);
  if (end == text || *end != '\0' || value < 0 || value > 255) {
    return false;
  }
  *out = static_cast<std::uint8_t>(value);
  return true;
}

void printUsage(FILE* stream, const char* executable) {
  std::fprintf(stream,
               "Usage: %s BAND0 BAND1 BAND2 BAND3 BAND4 BAND5 BAND6 [EXTRA]\n"
               "Each MSGEQ7 band level is an integer from 0 to 255.\n"
               "EXTRA is the eighth ADC read and should normally be 0.\n",
               executable);
}
}  // namespace

int main(int argc, char** argv) {
  if (argc == 2 && (std::string(argv[1]) == "--help" ||
                    std::string(argv[1]) == "-h")) {
    printUsage(stdout, argv[0]);
    return 0;
  }
  if (argc != 8 && argc != 9) {
    printUsage(stderr, argv[0]);
    return 2;
  }

  std::array<std::uint8_t, 7> bands{};
  for (std::size_t i = 0; i < bands.size(); ++i) {
    if (!parseLevel(argv[i + 1], &bands[i])) {
      std::fprintf(stderr, "Invalid band value '%s'; expected 0..255.\n",
                   argv[i + 1]);
      return 2;
    }
  }
  std::uint8_t extra = 0;
  if (argc == 9 && !parseLevel(argv[8], &extra)) {
    std::fprintf(stderr, "Invalid extra value '%s'; expected 0..255.\n", argv[8]);
    return 2;
  }

  FirmwareSimulator board;
  board.initialize();
  board.runBandFrame(bands, extra);
  const auto& frame = FastLED.frames.back();
  constexpr std::array<int, 6> starts = {0, 6, 12, 18, 24, 30};
  constexpr std::array<const char*, 6> names = {
      "gold", "blue", "red", "green", "purple", "yellow (bands 5+6)"};

  std::printf("Virtual WS2811 frame (%llu us; %zu LEDs)\n",
              static_cast<unsigned long long>(frame.atMicroseconds),
              frame.leds.size());
  for (std::size_t segment = 0; segment < starts.size(); ++segment) {
    const CRGB& color = frame.leds[static_cast<std::size_t>(starts[segment])];
    const int brightness = std::max({color.r, color.g, color.b});
    const int filled = (brightness * 16 + 254) / 255;
    std::printf("  %s LEDs %02d-%02d rgb=(%3u,%3u,%3u) [",
                names[segment], starts[segment], starts[segment] + 5,
                static_cast<unsigned int>(color.r),
                static_cast<unsigned int>(color.g),
                static_cast<unsigned int>(color.b));
    for (int cell = 0; cell < 16; ++cell) {
      std::putchar(cell < filled ? '#' : '.');
    }
    std::printf("]\n");
  }
  return 0;
}
