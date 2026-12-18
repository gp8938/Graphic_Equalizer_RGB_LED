#pragma once

// Testable logic for Graphic_Equalizer_RGB_LED
// This file is included by both the Arduino sketch and the host test

#include <Arduino.h>
#include <FastGPIO.h>
#include <FastLED.h>

#define NUM_LEDS 39
#define DATA_PIN 3
#define STROBE_PIN 2
#define RESET_PIN 4
#define ANALOG_PIN 0

byte spectrumValue[8];
CRGB leds[NUM_LEDS];
byte lead_dot = 0;

// Clamp helper (arduino constrain is macro, this works in both)
static inline int clamp_int(int v, int lo, int hi) { return v < lo ? lo : (v > hi ? hi : v); }

bool isBelowNoiseLevel() {
  for (byte i = 0; i < 6; i++) {
    if (spectrumValue[i] > 17) {
      return false;
    }
  }
  return true;
}

void blank() {
  for (int i = 0; i < NUM_LEDS; i++) {
    leds[i] = CRGB::Black;
  }
  FastLED.show();
}

void updateLEDs() {
  // 6 LEDs per band, 6 bands = 36 LEDs used (0-35), 39 total available
  for (byte i = 0; i <= 5; i++) {
    leds[i] = CRGB::Gold;
    leds[i].nscale8_video(spectrumValue[0]);
  }
  for (byte i = 6; i <= 11; i++) {
    leds[i] = CRGB::Blue;
    leds[i].nscale8_video(spectrumValue[1]);
  }
  for (byte i = 12; i <= 17; i++) {  // was <= 18 (off-by-one: 18 is index 19)
    leds[i] = CRGB::Red;
    leds[i].nscale8_video(spectrumValue[2]);
    FastLED.show();
  }
  for (byte i = 18; i <= 23; i++) {
    leds[i] = CRGB::Green;
    leds[i].nscale8_video(spectrumValue[3]);
  }
  for (byte i = 24; i <= 29; i++) {
    leds[i] = CRGB::Purple;
    leds[i].nscale8_video(spectrumValue[4]);
  }
  for (byte i = 30; i <= 35; i++) {  // was <= 39 (off-by-one: max index is 38)
    leds[i] = CRGB::Yellow;
    leds[i].nscale8_video(clamp_int(spectrumValue[5] + spectrumValue[6] - 20, 0, 255));
    FastLED.show();
  }
  // LEDs 36-38 remain unused (reserved)
}

void sine() {
  int bpm = 20;
  leds[lead_dot].b = 50;
  lead_dot = beatsin8(bpm, 0, NUM_LEDS - 1);  // bound to valid index
  FastLED.show();
  EVERY_N_MILLISECONDS(100) {
    fadeToBlackBy(leds, NUM_LEDS, 64);
  }
}
