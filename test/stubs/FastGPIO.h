#ifndef TEST_STUB_FASTGPIO_H
#define TEST_STUB_FASTGPIO_H

#include <vector>

#include "Arduino.h"

namespace FastGPIOTest {
struct PinWriteEvent {
  int pin;
  int value;
  std::uint64_t atMicroseconds;
};

inline std::vector<PinWriteEvent> writes;

inline void reset() { writes.clear(); }
}  // namespace FastGPIOTest

struct FastGPIO {
  template <int PIN>
  struct Pin {
    static void setOutput(int value) {
      FastGPIOTest::writes.push_back(
          {PIN, value, ArduinoTest::elapsedMicroseconds});
    }
  };
};

#endif
