#ifndef TEST_STUB_ARDUINO_H
#define TEST_STUB_ARDUINO_H

#include <cstddef>
#include <cstdint>
#include <deque>
#include <vector>

typedef std::uint8_t byte;

#define LOW 0
#define HIGH 1

namespace ArduinoTest {
struct AnalogReadEvent {
  int pin;
  int value;
  std::uint64_t atMicroseconds;
};

struct DelayEvent {
  unsigned int durationMicroseconds;
  std::uint64_t atMicroseconds;
};

inline std::deque<int> queuedAnalogValues;
inline std::vector<AnalogReadEvent> analogReads;
inline std::vector<DelayEvent> delays;
inline std::uint64_t elapsedMicroseconds = 0;

inline void reset() {
  queuedAnalogValues.clear();
  analogReads.clear();
  delays.clear();
  elapsedMicroseconds = 0;
}

inline void queueAnalogValues(const std::vector<int>& values) {
  queuedAnalogValues.insert(queuedAnalogValues.end(), values.begin(), values.end());
}
}  // namespace ArduinoTest

inline int analogRead(int pin) {
  const int value = ArduinoTest::queuedAnalogValues.empty()
                        ? 512
                        : ArduinoTest::queuedAnalogValues.front();
  if (!ArduinoTest::queuedAnalogValues.empty()) {
    ArduinoTest::queuedAnalogValues.pop_front();
  }
  ArduinoTest::analogReads.push_back(
      {pin, value, ArduinoTest::elapsedMicroseconds});
  return value;
}

inline long map(long x, long in_min, long in_max, long out_min, long out_max) {
  return (x - in_min) * (out_max - out_min) / (in_max - in_min) + out_min;
}

inline void delayMicroseconds(unsigned int duration) {
  ArduinoTest::delays.push_back(
      {duration, ArduinoTest::elapsedMicroseconds});
  ArduinoTest::elapsedMicroseconds += duration;
}

#endif
