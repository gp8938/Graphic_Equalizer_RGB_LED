#ifndef TEST_STUB_ARDUINO_H
#define TEST_STUB_ARDUINO_H

#include <stddef.h>
#include <stdint.h>

typedef uint8_t byte;

#define LOW 0
#define HIGH 1

inline int analogRead(int) { return 0; }

inline long map(long x, long in_min, long in_max, long out_min, long out_max) {
  return (x - in_min) * (out_max - out_min) / (in_max - in_min) + out_min;
}

inline int constrain(int value, int low, int high) {
  if (value < low) return low;
  if (value > high) return high;
  return value;
}

inline void delayMicroseconds(unsigned int) {}

#endif
