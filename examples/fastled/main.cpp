#define _GLIBCXX_USE_CXX11_ABI 0

#include <Arduino.h>
#include <FastLED.h>
#include <string>
#include <map>
#include "addr7seg.h"

// 30 LEDS is enough for 4 seven segment displays (4 x 7 = 28)
// and two more LEDS as colons. We'll be making a clock display.
#define NUM_LEDS 30
#define DATA_PIN 9


CRGB leds[NUM_LEDS];

// Initialize displays from array of offsets.
// The offset denotes what the starting LED index for the display is.
// The below code initializes four displays, creating a thousanths,
// hundredths, tens, and ones place in that order.
// In this example then, the ones place occupies LEDs 0-6.
// The tens occupy LEDs 7-13. The hundredths skip 14 and 15 (for the colon)
// and occupy LEDs 16-22. The thousandths occupy LEDs 23-30.
int offsets[4] = {23, 16, 7, 0};
AddrDisplay display(offsets);


/**
 * @brief Set the display to a std::string value.
 *
 * This acts as a shortcut to setting the display and then calling
 * FastLED.show() to display them.
 */
void set_display(std::string value) {
    std::map<int, int> map = display.get_display_map(value);
    for (int i=0; i<NUM_LEDS; i++) {
      if (i == 14 | i == 15) {

      } else {
        leds[i] = CRGB(0);
      }
    }

    for (auto const& [index, rgb] : map) {
        leds[index] = CRGB(rgb);
    }
    FastLED.show();
}



void setup() {
    // In this example we use WS2811 LEDs. Any which are
    // compatible with FastLED could in theory be used.
    FastLED.addLeds<WS2811, DATA_PIN, GRB>(leds, NUM_LEDS);
}


void loop() {
    // Step through all possible iterations for a 7 digit display: 0 - 9999
    for (int i=0; i<10000; i++) {
        // We're going to do a color sweep, but it's easier to do this
        // in HSV instead of RGB. We divide the current number by 255 and take
        // the remainder. This makes sure the value is always 255 or lower.
        CHSV color = CHSV(i % 255, 255, 255);

        // Then we set the color to the HSV color above, converting first to RGB,
        // then to uint32_t.
        display.set_color(hsv2rgb_fullspectrum(color).as_uint32_t());

        // Call set_display to display the value.
        set_display(std::to_string(out));

        // Wait for 10 ms.
        delay(10);
    }
}
