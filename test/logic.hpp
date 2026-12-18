#pragma once

// Testable logic extracted from Graphic_Equalizer_RGB_LED.ino
// Global state replicated for test access
extern byte spectrumValue[8];
extern CRGB leds[39];
extern byte lead_dot;

// Functions under test
bool isBelowNoiseLevel();
void blank();
void updateLEDs();
void sine();
