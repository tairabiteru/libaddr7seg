#pragma once
#include <map>
#include <vector>
#include <memory>
#include <string>

#include "single_display.h"
#include "segment_define.h"

using namespace Segment;


/**
 * @class AddrDisplay
 * @brief An addressable multi-display.
 *
 * This class is used to create "multi-displays." That is, sets
 * of seven segment displays chained together. In this way, we can
 * treat (as an example) 4 displays as one unified display.
 */
class AddrDisplay {
  private:
    std::vector<AddrSingleDisplay> displays;
    uint16_t num_displays = 0;

  public:
    template <typename... Args>
    AddrDisplay(Args... args) {
      static_assert((std::is_same<Args, int>::value && ...),
                      "AddrDisplay only accepts type int");

      std::vector<int> offsets = { args... };

      for (auto offset : offsets) {
        AddrSingleDisplay display(offset);
        this->displays.push_back(display);
        this->num_displays++;
      }
    }

    /**
     * @brief Initialize a multi-display from a vector of offsets.
     *
     * @param offsets A vector of int denoting the offsets of each individual display.
     * @return AddrDisplay A display object.
     */
    AddrDisplay(std::vector<int> offsets) {
      for (auto offset : offsets) {
        AddrSingleDisplay display(offset);
        this->displays.push_back(display);
        this->num_displays++;
      }
    }

    template <size_t N>
    AddrDisplay(const int (&offsets)[N]) {
      for (int i=0; i<N; i++) {
        AddrSingleDisplay display(offsets[i]);
        this->displays.push_back(display);
        this->num_displays++;
      }
    }

    /**
     * @brief Sets the color of all individual displays.
     *
     * @param color A uint32_t 24-bit RGB color value
     */
    void set_color(uint32_t color) {
      for (int i=0; i<this->num_displays; i++) {
        this->displays[i].set_color(color);
      }
    }

    /**
     * @brief Obtains a mapping of segment indexes to color values.
     *
     * This function is called to obtain information which can be passed
     * to the driver library. It calculates the color values of each index
     * based on the string representation of the display.
     *
     * @param value An std::string of the value which is to be displayed.
     * This value must not be longer in length than the number of displays.
     * @return std::map<int, int> A mapping of segment indexes to 24-bit RGB values.
     */
    std::map<int, int> get_display_map(std::string value) {
      std::map<int, int> leds;
      int start_idx = this->num_displays - value.length();

      for (int i=start_idx; i<this->num_displays; i++) {
        char chr = value.at(i-start_idx);
        std::map<int, int> map = this->displays[i].get_display(chr);

        for (auto const& [key, value]: map) {
          leds[key] = value;
        }
      }
      return leds;
    }
};
