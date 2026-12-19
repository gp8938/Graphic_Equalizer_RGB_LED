#include <array>
#include <cassert>
#include <cstdio>

#include "stubs/Arduino.h"
#include "stubs/FastGPIO.h"
#include "stubs/FastLED.h"
#include "../Graphic_Equalizer_RGB_LED.ino"
#include "simulator.hpp"

void test_virtual_board_runs_the_real_sketch() {
  FirmwareSimulator board;
  board.initialize();
  board.runRawFrame({1023, 20, 20, 20, 20, 20, 20, 20});

  assert(ArduinoTest::analogReads.size() == 8);
  assert(ArduinoTest::analogReads[0].pin == ANALOG_PIN);
  assert(FastLED.frames.size() == 1);
  assert(FastLED.frames[0].leds.size() == NUM_LEDS);
  assert(FastLED.frames[0].leds[0].r > 0);
  std::printf("virtual board executes the sketch end to end\n");
}

bool sameRgb(const CRGB& actual, const CRGB& expected) {
  return actual.r == expected.r && actual.g == expected.g && actual.b == expected.b;
}

void assertSegment(const SimulatedLedFrame& frame, int first, int count,
                   const CRGB& expected) {
  for (int i = first; i < first + count; ++i) {
    assert(sameRgb(frame.leds[static_cast<std::size_t>(i)], expected));
  }
}

void test_setup_registers_the_ws2811_strip() {
  FirmwareSimulator board;
  board.initialize();
  assert(FastLED.registeredChipset == WS2811);
  assert(FastLED.registeredDataPin == DATA_PIN);
  assert(FastLED.registeredColorOrder == RGB);
  assert(FastLED.registeredCount == NUM_LEDS);
}

void test_setup_drives_control_pins_low() {
  FirmwareSimulator board;
  board.initialize();
  assert(FastGPIOTest::writes.size() == 2);
  assert(FastGPIOTest::writes[0].pin == STROBE_PIN);
  assert(FastGPIOTest::writes[0].value == LOW);
  assert(FastGPIOTest::writes[1].pin == RESET_PIN);
  assert(FastGPIOTest::writes[1].value == LOW);
}

void test_loop_reads_eight_adc_samples_in_order() {
  FirmwareSimulator board;
  board.initialize();
  const std::array<int, 8> samples = {20, 100, 200, 300, 400, 500, 1023, 0};
  board.runRawFrame(samples);
  assert(ArduinoTest::analogReads.size() == samples.size());
  for (std::size_t i = 0; i < samples.size(); ++i) {
    assert(ArduinoTest::analogReads[i].pin == ANALOG_PIN);
    assert(ArduinoTest::analogReads[i].value == samples[i]);
  }
}

void test_loop_observes_datasheet_delays() {
  FirmwareSimulator board;
  board.initialize();
  board.runRawFrame({20, 20, 20, 20, 20, 20, 20, 20});
  assert(ArduinoTest::delays.size() == 18);
  assert(ArduinoTest::delays[0].durationMicroseconds == 100);
  assert(ArduinoTest::delays[1].durationMicroseconds == 100);
  for (std::size_t i = 2; i < ArduinoTest::delays.size(); ++i) {
    assert(ArduinoTest::delays[i].durationMicroseconds == 36);
  }
  assert(ArduinoTest::elapsedMicroseconds == 776);
}

void test_loop_reads_after_each_low_strobe() {
  FirmwareSimulator board;
  board.initialize();
  board.runRawFrame({20, 20, 20, 20, 20, 20, 20, 20});
  assert(ArduinoTest::analogReads.size() == 8);
  for (std::size_t i = 0; i < ArduinoTest::analogReads.size(); ++i) {
    assert(ArduinoTest::analogReads[i].atMicroseconds == 236 + 72 * i);
  }
}

void test_loop_pin_sequence_matches_reset_and_strobe_protocol() {
  FirmwareSimulator board;
  board.initialize();
  const std::size_t setupWrites = FastGPIOTest::writes.size();
  board.runRawFrame({20, 20, 20, 20, 20, 20, 20, 20});
  assert(FastGPIOTest::writes.size() == setupWrites + 18);
  const auto& writes = FastGPIOTest::writes;
  assert(writes[setupWrites].pin == RESET_PIN && writes[setupWrites].value == HIGH);
  assert(writes[setupWrites].atMicroseconds == 0);
  assert(writes[setupWrites + 1].pin == RESET_PIN && writes[setupWrites + 1].value == LOW);
  assert(writes[setupWrites + 1].atMicroseconds == 100);
  for (std::size_t i = 0; i < 8; ++i) {
    const std::size_t lowIndex = setupWrites + 2 + i * 2;
    assert(writes[lowIndex].pin == STROBE_PIN && writes[lowIndex].value == LOW);
    assert(writes[lowIndex].atMicroseconds == 200 + 72 * i);
    assert(writes[lowIndex + 1].pin == STROBE_PIN && writes[lowIndex + 1].value == HIGH);
    assert(writes[lowIndex + 1].atMicroseconds == 236 + 72 * i);
  }
}

void test_adc_values_are_clamped_by_the_firmware() {
  FirmwareSimulator board;
  board.initialize();
  board.runRawFrame({20, 1023, 0, 2048, 21, 1022, 19, 500});
  assert(spectrumValue[0] == 0);
  assert(spectrumValue[1] == 255);
  assert(spectrumValue[2] == 0);
  assert(spectrumValue[3] == 255);
  assert(spectrumValue[4] == 0);
  assert(spectrumValue[5] == 254);
  assert(spectrumValue[6] == 0);
  assert(spectrumValue[7] == 122);
}

void test_all_bands_map_to_their_six_led_segments() {
  FirmwareSimulator board;
  board.initialize();
  board.runBandFrame({255, 255, 255, 255, 255, 128, 128}, 255);
  assert(FastLED.frames.size() == 1);
  const SimulatedLedFrame& frame = FastLED.frames[0];
  assertSegment(frame, 0, 6, CRGB::Gold);
  assertSegment(frame, 6, 6, CRGB::Blue);
  assertSegment(frame, 12, 6, CRGB::Red);
  assertSegment(frame, 18, 6, CRGB::Green);
  assertSegment(frame, 24, 6, CRGB::Purple);
  CRGB combined = CRGB::Yellow;
  combined.nscale8_video(236);
  assertSegment(frame, 30, 6, combined);
  assertSegment(frame, 36, 3, CRGB::Black);
}

void test_each_low_band_updates_only_its_own_segment() {
  constexpr std::array<int, 5> starts = {0, 6, 12, 18, 24};
  const std::array<CRGB, 5> colors = {
      CRGB::Gold, CRGB::Blue, CRGB::Red, CRGB::Green, CRGB::Purple};
  for (std::size_t band = 0; band < colors.size(); ++band) {
    FirmwareSimulator board;
    board.initialize();
    std::array<std::uint8_t, 7> levels{};
    levels[band] = 255;
    board.runBandFrame(levels);
    const SimulatedLedFrame& frame = FastLED.frames[0];
    for (std::size_t segment = 0; segment < colors.size(); ++segment) {
      assertSegment(frame, starts[segment], 6,
                    segment == band ? colors[segment] : CRGB::Black);
    }
    assertSegment(frame, 30, 6, CRGB::Black);
  }
}

void test_extra_eighth_read_does_not_light_the_strip() {
  FirmwareSimulator board;
  board.initialize();
  board.runBandFrame({0, 0, 0, 0, 0, 0, 0}, 255);
  assert(spectrumValue[7] == 255);
  assert(FastLED.frames.size() == 1);
  assertSegment(FastLED.frames[0], 0, NUM_LEDS, CRGB::Black);
}

void test_final_segment_clamps_combined_level_at_255() {
  FirmwareSimulator board;
  board.initialize();
  board.runBandFrame({0, 0, 0, 0, 0, 255, 255});
  assertSegment(FastLED.frames[0], 30, 6, CRGB::Yellow);
}

void test_noise_boundary_is_silent_but_next_level_is_active() {
  FirmwareSimulator board;
  board.initialize();
  board.runBandFrame({17, 17, 17, 17, 17, 17, 17});
  assertSegment(FastLED.frames[0], 0, NUM_LEDS, CRGB::Black);
  board.runBandFrame({18, 0, 0, 0, 0, 0, 0});
  assert(FastLED.frames.size() == 2);
  assert(FastLED.frames[1].leds[0].r > 0);
}

void test_seventh_frequency_band_can_wake_the_display() {
  FirmwareSimulator board;
  board.initialize();
  board.runBandFrame({0, 0, 0, 0, 0, 0, 50});
  assert(FastLED.frames[0].leds[30].r > 0);
  assert(FastLED.frames[0].leds[30].g > 0);
}

void test_blank_frame_clears_previous_leds() {
  FirmwareSimulator board;
  board.initialize();
  board.runBandFrame({255, 0, 0, 0, 0, 0, 0});
  board.runBandFrame({0, 0, 0, 0, 0, 0, 0});
  assert(FastLED.frames.size() == 2);
  assertSegment(FastLED.frames[1], 0, NUM_LEDS, CRGB::Black);
}

void test_frame_history_keeps_immutable_snapshots() {
  FirmwareSimulator board;
  board.initialize();
  board.runBandFrame({255, 0, 0, 0, 0, 0, 0});
  board.runBandFrame({0, 255, 0, 0, 0, 0, 0});
  assert(FastLED.frames.size() == 2);
  assertSegment(FastLED.frames[0], 0, 6, CRGB::Gold);
  assertSegment(FastLED.frames[1], 0, 6, CRGB::Black);
  assertSegment(FastLED.frames[1], 6, 6, CRGB::Blue);
}

void test_every_loop_publishes_exactly_one_frame() {
  FirmwareSimulator board;
  board.initialize();
  board.runBandFrame({255, 0, 0, 0, 0, 0, 0});
  board.runBandFrame({0, 0, 0, 0, 0, 0, 0});
  assert(FastLED.showCalls == 2);
  assert(FastLED.frames.size() == 2);
}

void test_simulated_frame_timestamp_matches_firmware_delays() {
  FirmwareSimulator board;
  board.initialize();
  board.runBandFrame({255, 0, 0, 0, 0, 0, 0});
  assert(FastLED.frames.size() == 1);
  assert(FastLED.frames[0].atMicroseconds == 776);
}

void test_simulator_reset_discards_previous_frame_and_inputs() {
  FirmwareSimulator board;
  board.initialize();
  board.runBandFrame({255, 0, 0, 0, 0, 0, 0});
  assert(!FastLED.frames.empty());
  board.reset();
  assert(FastLED.frames.empty());
  assert(FastLED.showCalls == 0);
  assert(ArduinoTest::analogReads.empty());
  assert(FastGPIOTest::writes.empty());
  for (byte value : spectrumValue) assert(value == 0);
  for (const CRGB& led : leds) assert(sameRgb(led, CRGB::Black));
  assert(lead_dot == 0);
}

void test_run_frame_initializes_board_automatically() {
  FirmwareSimulator board;
  board.runRawFrame({1023, 20, 20, 20, 20, 20, 20, 20});
  assert(FastLED.registeredCount == NUM_LEDS);
  assert(FastLED.frames.size() == 1);
}

void test_run_frame_consumes_exactly_eight_samples() {
  FirmwareSimulator board;
  board.initialize();
  board.runRawFrame({20, 20, 20, 20, 20, 20, 20, 20});
  assert(ArduinoTest::queuedAnalogValues.empty());
}

void test_multiple_frames_advance_virtual_time_cumulatively() {
  FirmwareSimulator board;
  board.initialize();
  board.runBandFrame({255, 0, 0, 0, 0, 0, 0});
  board.runBandFrame({0, 255, 0, 0, 0, 0, 0});
  assert(FastLED.frames.size() == 2);
  assert(FastLED.frames[0].atMicroseconds == 776);
  assert(FastLED.frames[1].atMicroseconds == 1552);
}

void test_band_level_conversion_round_trips_every_byte() {
  for (int level = 0; level <= 255; ++level) {
    const int raw = FirmwareSimulator::adcForLevel(static_cast<std::uint8_t>(level));
    const int actual = clamp_int(map(raw, 20, 1023, 0, 255), 0, 255);
    assert(actual == level);
  }
  std::printf("all byte levels round-trip through virtual ADC\n");
}

int main() {
  test_virtual_board_runs_the_real_sketch();
  test_setup_registers_the_ws2811_strip();
  test_setup_drives_control_pins_low();
  test_loop_reads_eight_adc_samples_in_order();
  test_loop_observes_datasheet_delays();
  test_loop_reads_after_each_low_strobe();
  test_loop_pin_sequence_matches_reset_and_strobe_protocol();
  test_adc_values_are_clamped_by_the_firmware();
  test_all_bands_map_to_their_six_led_segments();
  test_each_low_band_updates_only_its_own_segment();
  test_extra_eighth_read_does_not_light_the_strip();
  test_final_segment_clamps_combined_level_at_255();
  test_noise_boundary_is_silent_but_next_level_is_active();
  test_seventh_frequency_band_can_wake_the_display();
  test_blank_frame_clears_previous_leds();
  test_frame_history_keeps_immutable_snapshots();
  test_every_loop_publishes_exactly_one_frame();
  test_simulated_frame_timestamp_matches_firmware_delays();
  test_simulator_reset_discards_previous_frame_and_inputs();
  test_run_frame_initializes_board_automatically();
  test_run_frame_consumes_exactly_eight_samples();
  test_multiple_frames_advance_virtual_time_cumulatively();
  test_band_level_conversion_round_trips_every_byte();
  std::printf("23 firmware simulation tests passed\n");
  return 0;
}
