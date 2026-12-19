# Graphic Equalizer RGB LED

This project uses an RGB LED strip to visualize audio spectrum data in real-time. The visualization is achieved by mapping audio spectrum values to different colors and brightness levels on the LED strip.

## Features
- Real-time audio spectrum visualization
- Customizable LED colors and brightness
- Noise filtering to ignore low-level signals
- Sine wave animation for idle mode

## Requirements
- Arduino-compatible microcontroller
- WS2811 or compatible RGB LED strip
- Audio spectrum analyzer IC (e.g., MSGEQ7)
- FastLED library
- FastGPIO library

## Installation
1. Clone this repository:
   ```bash
   git clone https://github.com/yourusername/Graphic_Equalizer_RGB_LED.git
   ```
2. Open `Graphic_Equalizer_RGB_LED.ino` in the Arduino IDE.
3. Install the required libraries via the Arduino Library Manager:
   - FastLED
   - FastGPIO
4. Wire the hardware using the table below (the pin constants live in `src/logic.h` and are the single source of truth).
5. Upload the code to your microcontroller.

## Wiring

| Arduino pin | Constant (`src/logic.h`) | MSGEQ7 / strip pin |
|---|---|---|
| 3 | `DATA_PIN` | WS2811 data in |
| 2 | `STROBE_PIN` | MSGEQ7 STROBE |
| 4 | `RESET_PIN` | MSGEQ7 RESET |
| A0 (`0`) | `ANALOG_PIN` | MSGEQ7 OUT (audio envelope) |
| 5V | — | MSGEQ7 VDD, LED strip 5V |
| GND | — | MSGEQ7 GND, LED strip GND |

The MSGEQ7 also needs its usual 200 kHz clock (or the module's onboard oscillator) plus the standard 22 pF / 180 kΩ filter network on OUT — see the MSGEQ7 datasheet.

Timing in the sketch: RESET is held HIGH for 100 µs before each frame, and STROBE is toggled with 36 µs gaps, per the datasheet minimums.

## Usage
- Power on the system and play audio through the connected input.
- The LED strip will visualize the audio spectrum in real-time.
- If no audio is detected, the LEDs will turn off.
- Use the sine wave animation function for a dynamic idle mode.

## Host-side Simulator (no hardware required)

The sketch can be exercised on a normal computer. The host simulator compiles the
actual `setup()` and `loop()` functions against virtual Arduino/FastGPIO/FastLED
stubs, feeds in seven MSGEQ7 band levels (0–255), and prints the resulting six
LED segments as a terminal preview:

```bash
cd test
bash run_host_tests.sh

g++ -std=c++17 -Wall -Wextra -Istubs -o simulate simulate.cpp
./simulate 255 128 0 0 0 0 0
```

The simulator records ADC reads, RESET/STROBE transitions, microsecond delays,
and rendered LED frames. It validates firmware logic and the timing values used
by the sketch; it does not model analog noise, the MSGEQ7 clock/filter circuit,
WS2811 electrical signaling, or actual LED power behavior.

## Customization
- Modify the `NUM_LEDS` and `DATA_PIN` constants in the code to match your LED strip configuration.
- Adjust the `map` function parameters to fine-tune the spectrum value mapping.
- Change the colors in the `updateLEDs` function to customize the visualization.

## License
This project is licensed under the MIT License. See the [LICENSE](LICENSE) file for details.
