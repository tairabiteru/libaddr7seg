#pragma once
#include <map>
#include <optional>


namespace Segment {
  /**
   * @class State
   * @brief Represents the states a display can be in.
   *
   * This abstracts the state of segments to be a binary number where
   * each place represents a segment of the display.
   *
   * Segments are ordered as such:
   *
   *     ----A----
   *     |       |
   *     F       B
   *     |       |
   *     ----G----
   *     |       |
   *     E       C
   *     |       |
   *     ----D----
   *
   * In a given state:
   *   ONE = 0b0000110
   *           ABCDEFG
   * Each place represents the alphabet names of each segment.
   * A "1" in a letter's position states that the segment should be on.
   * A "0" states it should be off.
   */
  enum class State {
    OFF      = 0b0000000,
    ONE      = 0b0000110,
    TWO      = 0b1011011,
    THREE    = 0b1001111,
    FOUR     = 0b1100110,
    FIVE     = 0b1101101,
    SIX      = 0b1111101,
    SEVEN    = 0b0000111,
    EIGHT    = 0b1111111,
    NINE     = 0b1101111,
    ZERO     = 0b0111111,
    LETTER_E = 0b1111001,
    LETTER_r = 0b1010000,
    LETTER_y = 0b1110010,
    LETTER_S = FIVE,
    LETTER_n = 0b1010100,
    LETTER_c = 0b1011000,
    LETTER_o = 0b1011100,
    LETTER_C = 0b0111001,
    LETTER_F = 0b1110001,
    LETTER_A = 0b1110111,
    LETTER_I = ONE,
    LETTER_L = 0b0111000
  };


  enum class Letter {
    A = 'A',
    B = 'B',
    C = 'C',
    D = 'D',
    E = 'E',
    F = 'F',
    G = 'G'
  };

  /**
   * Array of Letter.
   *
   * This is required for iteration later when we need to step through
   * all possible Letters in "normal order" as C++ does not allow you to
   * iterate through an enum in that manner.
   */
  const Letter LETTER_ORDER[7] = {
    Letter::A,
    Letter::B,
    Letter::C,
    Letter::D,
    Letter::E,
    Letter::F,
    Letter::G
  };

  /**
   * @brief Obtain a Letter given a char.
   *
   * Allows you to turn chars into Letter.
   *
   * @param value A char of the letter you want to get.
   * @returns The corresponding Letter, or std::nullopt if none match.
   */
  std::optional<Letter> toLetter(char value) {
    for (int i=0; i<7; i++) {
        if (static_cast<char>(LETTER_ORDER[i]) == value) {
            return LETTER_ORDER[i];
        }
    }
    return std::nullopt;
  }

  // Mapping of chars to their corresponding states.
  // Mainly for convenience.
  const std::map<char, State> CHAR_MAP = {
    {'1', State::ONE},
    {'2', State::TWO},
    {'3', State::THREE},
    {'4', State::FOUR},
    {'5', State::FIVE},
    {'6', State::SIX},
    {'7', State::SEVEN},
    {'8', State::EIGHT},
    {'9', State::NINE},
    {'0', State::ZERO},
    {'E', State::LETTER_E},
    {'r', State::LETTER_r},
    {'S', State::LETTER_S},
    {'y', State::LETTER_y},
    {'n', State::LETTER_n},
    {'c', State::LETTER_c},
    {' ', State::OFF},
    {'F', State::LETTER_F},
    {'A', State::LETTER_A},
    {'I', State::LETTER_I},
    {'L', State::LETTER_L},
    {'C', State::LETTER_C},
    {'o', State::LETTER_o},
    {'n', State::LETTER_n}
  };
}
