#ifndef FELIX_BUTTON_H
#define FELIX_BUTTON_H

#include <Arduino.h>

#include "utils/DigitalInput.h"

namespace Felix8A {

  class Button {
  public:
    enum class Event : uint8_t {
      None,
      Press,
      Release,
      Click,
      DoubleClick,
      TripleClick,
      QuadrupleClick,
      Hold
    };

    explicit Button(uint8_t pin, bool activeLow = true, uint16_t debounceTime = 50);

    /* Lifecycle */
    void begin(bool usePullup = true);
    void update();

    /* Queries */
    bool isDown() const { return _stableState; }
    bool isHeld() const { return _state == State::Held; }

    /* Event Polling */
    Event poll() {
      Event e = _event;
      _event  = Event::None;
      return e;
    }

    /* Event Methods */
    bool wasPressed() { return consume(Event::Press); }
    bool wasReleased() { return consume(Event::Release); }
    bool wasClicked() { return consume(Event::Click); }
    bool wasDoubleClicked() { return consume(Event::DoubleClick); }
    bool wasTripleClicked() { return consume(Event::TripleClick); }
    bool wasQuadrupleClicked() { return consume(Event::QuadrupleClick); }
    bool wasHeld() { return consume(Event::Hold); }

    /* Configuration */
    void     setHoldTime(uint16_t ms) { _holdTime = ms; }
    uint16_t holdTime() const { return _holdTime; }
    void     setMultiClickTime(uint16_t ms) { _multiClickTime = ms; }
    uint16_t multiClickTime() const { return _multiClickTime; }
    void     setDebounceTime(uint16_t ms) { _debounceTime = ms; }
    uint16_t debounceTime() const { return _debounceTime; }

  private:
    enum class State : uint8_t { Idle, Pressed, Held, WaitingMulti };

    /* Consume Event */
    bool consume(Event e) {
      if (_event == e) {
        _event = Event::None;
        return true;
      }
      return false;
    }

    /* State machine */
    void handleStableChange(uint32_t now);
    void handleHold(uint32_t now);
    void handleClickTimeout(uint32_t now);

    void resetClicks() { _clickCount = 0; }

    /* Data */
    DigitalInput _input;

    uint16_t _debounceTime;
    uint16_t _holdTime       = 1000;
    uint16_t _multiClickTime = 300;

    State _state = State::Idle;
    Event _event = Event::None;

    uint32_t _lastDebounceTime = 0;
    uint32_t _pressedTime      = 0;
    uint32_t _lastReleaseTime  = 0;

    bool _stableState = false;
    bool _lastReading = false;
    bool _holdFired   = false;

    uint8_t _clickCount = 0;
  };

  /* Latching Switch */

  class Switch : public DigitalInput {
  public:
    explicit Switch(uint8_t pin, bool activeLow = true) : DigitalInput(pin, activeLow) {}

    bool isLatched() const { return state(); }
  };

  /* Limit Switch */

  enum class LimitSwitchContactType : uint8_t { NO, NC };

  class LimitSwitch : public DigitalInput {
  public:
    explicit LimitSwitch(uint8_t pin, LimitSwitchContactType type = LimitSwitchContactType::NO)
        : DigitalInput(pin, true), _type(type) {}

    bool triggered() const { return _type == LimitSwitchContactType::NO ? state() : !state(); }

    LimitSwitchContactType contactType() const { return _type; }

    void setContactType(LimitSwitchContactType type) { _type = type; }

  private:
    LimitSwitchContactType _type;
  };

} // namespace Felix8A

#endif // FELIX_BUTTON_H
