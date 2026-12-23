#ifndef FELIX8A_H
#define FELIX8A_H

#include "components/FelixButton.h"
#include "components/FelixLED.h"
#include "components/FelixRGB.h"

#include "components/FelixPotentiometer.h"

#include "components/color/Felix32.h"

#include "helpers/helpers.h"

namespace Felix8A {
  class StatusLight2 {
  public:
    enum class StatusColor2 : uint8_t { Off, Red, Green };

    StatusLight2(uint8_t red, uint8_t green, bool activeLow = false);

    void begin();

    void set(StatusColor2 color);

    void red() { set(StatusColor2::Red); }
    void green() { set(StatusColor2::Green); }
    void off() { set(StatusColor2::Off); }

    StatusColor2 state() const { return _current; }

    bool isRed() const { return _current == StatusColor2::Red; }
    bool isGreen() const { return _current == StatusColor2::Green; }
    bool isOff() const { return _current == StatusColor2::Off; }

  private:
    LED _red;
    LED _green;

    StatusColor2 _current = StatusColor2::Off;
  };

  class StatusLight3 {
  public:
    enum class StatusColor3 : uint8_t { Off, Red, Amber, Green };

    StatusLight3(uint8_t red, uint8_t amber, uint8_t green, bool activeLow = false);

    void begin();

    void set(StatusColor3 color);

    void red() { set(StatusColor3::Red); }
    void amber() { set(StatusColor3::Amber); }
    void green() { set(StatusColor3::Green); }
    void off() { set(StatusColor3::Off); }

    StatusColor3 state() const { return _current; }

    bool isRed() const { return _current == StatusColor3::Red; }
    bool isAmber() const { return _current == StatusColor3::Amber; }
    bool isGreen() const { return _current == StatusColor3::Green; }
    bool isOff() const { return _current == StatusColor3::Off; }

  private:
    LED _red;
    LED _amber;
    LED _green;

    StatusColor3 _current = StatusColor3::Off;
  };

  class StatusLight5 {
  public:
    enum class StatusColor5 : uint8_t { Off, Red, Amber, Green, Blue, White };

    StatusLight5(
        uint8_t red,
        uint8_t amber,
        uint8_t green,
        uint8_t blue,
        uint8_t white,
        bool    activeLow = false
    );

    void begin();

    void set(StatusColor5 color);

    void red() { set(StatusColor5::Red); }
    void amber() { set(StatusColor5::Amber); }
    void green() { set(StatusColor5::Green); }
    void blue() { set(StatusColor5::Blue); }
    void white() { set(StatusColor5::White); }
    void off() { set(StatusColor5::Off); }

    StatusColor5 state() const { return _current; }

    bool isRed() const { return _current == StatusColor5::Red; }
    bool isAmber() const { return _current == StatusColor5::Amber; }
    bool isGreen() const { return _current == StatusColor5::Green; }
    bool isBlue() const { return _current == StatusColor5::Blue; }
    bool isWhite() const { return _current == StatusColor5::White; }
    bool isOff() const { return _current == StatusColor5::Off; }

  private:
    LED _red;
    LED _amber;
    LED _green;
    LED _blue;
    LED _white;

    StatusColor5 _current = StatusColor5::Off;
  };

} // namespace Felix8A

#endif // FELIX8A_H
