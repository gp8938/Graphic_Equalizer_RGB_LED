// Testable logic for Graphic_Equalizer_RGB_LED
// This file is included by both the Arduino sketch and the host test

#include <Arduino.h>
#include <FastGPIO.h>
#include <FastLED.h>

#define NUM_LEDS 39
#define DATA_PIN 3

byte analogPin = 0;
byte strobePin = 2;
byte resetPin = 3;

byte spectrumValue[8];
CRGB leds[NUM_LEDS];
byte lead_dot = 0;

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
  for (byte i = 0; i <= 5; i++) {
    leds[i] = CRGB::Gold;
    leds[i].nscale8_video(spectrumValue[0]);
  }
  for (byte i = 6; i <= 11; i++) {
    leds[i] = CRGB::Blue;
    leds[i].nscale8_video(spectrumValue[1]);
  }
  for (byte i = 12; i <= 18; i++) {
    leds[i] = CRGB::Red;
    leds[i].nscale8_video(spectrumValue[2]);
    FastLED.show();
  }
  for (byte i = 19; i <= 24; i++) {
    leds[i] = CRGB::Green;
    leds[i].nscale8_video(spectrumValue[3]);
  }
  for (byte i = 25; i <= 30; i++) {
    leds[i] = CRGB::Purple;
    leds[i].nscale8_video(spectrumValue[4]);
  }
  for (byte i = 31; i <= 39; i++) {
    leds[i] = CRGB::Yellow;
    leds[i].nscale8_video(constrain(spectrumValue[5] + spectrumValue[6] - 20, 0, 255));
    FastLED.show();
  }
}

void sine() {
  int bpm = 20;
  leds[lead_dot].b = 50;
  lead_dot = beatsin8(bpm, 0, NUM_LEDS);
  FastLED.show();
  EVERY_N_MILLISECONDS(100) {
    fadeToBlackBy(leds, NUM_LEDS, 64);
  }
}
