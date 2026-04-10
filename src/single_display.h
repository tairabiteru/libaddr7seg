#pragma once
#include <memory>
#include "segment_define.h"

using namespace Segment;


/**
 * @class AddrSingleDisplay
 * @brief Represents a single addressable seven segment display.
 *
 * A full display is often made of more than one digit. This class
 * defines the behavior of a single digit. The order of the display
 * segments is defined by the order[7] attribute, and is hard coded.
 * (I'll probably change that in the future.) Note that in order to
 * use this with a custom built display, you'd need to change this.
 * Otherwise you'll get a bunch of garbled nonsensical output. If you
 * happen to use the same segment order as me when making your display,
 * then you don't need to change it.
 */
class AddrSingleDisplay {
  private:
    Letter order[7] = {Letter::D, Letter::C, Letter::B, Letter::A, Letter::F, Letter::G, Letter::E};
    int leds[7];
    int start = 0;
    uint32_t color = 0x8800ff;

  public:

    /**
     * @brief Make a single display.
     *
     * The starting index denotes the position of the display in the entire strip.
     *
     * @param starting_index An integer denoting the starting position of this display.
     */
    AddrSingleDisplay(int starting_index) {
      this->start = starting_index;
    }

    /**
     * @brief Set the color of the display.
     *
     * @param color A uint32_t 24-bit color value. Ex: 0x8800ff
     */
    void set_color(uint32_t color) {
      this->color = color;
    }

    /**
     * @brief Given a Letter, obtain the index of the segment it corresponds to.
     *
     * @param letter The Letter whose index you want to get.
     */
    int get_segment_index(Letter letter) {
      int i;

      for (i=0; i<7; i++) {
        if (letter == this->order[i]) {
          break;
        }
      }
      return this->start + i;
    }

    /**
     * @brief Get the display mapping for a given char.
     *
     * This method creates a mapping of int to int, where the keys
     * are indicies of LEDs in the strip, and the values are uint32_t
     * 24-bit color values. (Which are set by the display's color.)
     *
     * @param value The char whose display map you want to get.
     * @returns A mapping of strip indicies to 24-bit color values.
     */
    std::map<int, int> get_display(char value) {
      State seg_state = CHAR_MAP.at(value);
      int seg_value = static_cast<int>(seg_state);
      std::map<int, int> leds;

      for (int i=0; i<7; i++) {
        Letter letter = LETTER_ORDER[i];
        int idx = this->get_segment_index(letter);

        if (seg_value & 1 == 1) {
          leds[idx] = this->color;
        } else {
          leds[idx] = 0x0;
        }
        seg_value = seg_value >> 1;
      }
      return leds;
    }
};
