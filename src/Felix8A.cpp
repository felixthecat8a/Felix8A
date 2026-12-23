#include "Felix8A.h"

namespace Felix8A {

  /* StatusLight2 (red/green) */

  StatusLight2::StatusLight2(uint8_t red, uint8_t green, bool activeLow)
      : _red(red, activeLow), _green(green, activeLow) {}

  void StatusLight2::begin() {
    _red.begin();
    _green.begin();

    off();
  }

  void StatusLight2::set(StatusColor2 color) {
    _red.off();
    _green.off();

    switch (color) {
      case StatusColor2::Red: _red.on(); break;
      case StatusColor2::Green: _green.on(); break;
      case StatusColor2::Off: break;
    }

    _current = color;
  }

  /* StatusLight3 (red/amber/green) */

  StatusLight3::StatusLight3(uint8_t red, uint8_t amber, uint8_t green, bool activeLow)
      : _red(red, activeLow), _amber(amber, activeLow), _green(green, activeLow) {}

  void StatusLight3::begin() {
    _red.begin();
    _amber.begin();
    _green.begin();

    off();
  }

  void StatusLight3::set(StatusColor3 color) {
    _red.off();
    _amber.off();
    _green.off();

    switch (color) {
      case StatusColor3::Red: _red.on(); break;
      case StatusColor3::Amber: _amber.on(); break;
      case StatusColor3::Green: _green.on(); break;
      case StatusColor3::Off: break;
    }

    _current = color;
  }

  /* StatusLight5 (red/amber/green/blue/white) */

  StatusLight5::StatusLight5(
      uint8_t red, uint8_t amber, uint8_t green, uint8_t blue, uint8_t white, bool activeLow
  )
      : _red(red, activeLow), _amber(amber, activeLow), _green(green, activeLow),
        _blue(blue, activeLow), _white(white, activeLow) {}

  void StatusLight5::begin() {
    _red.begin();
    _amber.begin();
    _green.begin();
    _blue.begin();
    _white.begin();

    off();
  }

  void StatusLight5::set(StatusColor5 color) {
    _red.off();
    _amber.off();
    _green.off();
    _blue.off();
    _white.off();

    switch (color) {
      case StatusColor5::Red: _red.on(); break;
      case StatusColor5::Amber: _amber.on(); break;
      case StatusColor5::Green: _green.on(); break;
      case StatusColor5::Blue: _blue.on(); break;
      case StatusColor5::White: _white.on(); break;
      case StatusColor5::Off: break;
    }

    _current = color;
  }

} // namespace Felix8A
