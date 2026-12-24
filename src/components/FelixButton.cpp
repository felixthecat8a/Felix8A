#include "FelixButton.h"

namespace Felix8A {

  Button::Button(uint8_t pin, bool activeLow, uint16_t debounceTime)
      : _input(pin, activeLow), _debounceTime(debounceTime) {}

  void Button::begin(bool usePullup) {
    _input.begin(usePullup);

    _stableState = _input.state();
    _lastReading = _stableState;

    _state = State::Idle;
    _event = Event::None;

    _lastDebounceTime = millis();
    _pressedTime      = 0;
    _lastReleaseTime  = 0;

    _clickCount = 0;
    _holdFired  = false;
  }

  void Button::update() {
    uint32_t now = millis();
    _input.update();
    bool reading = _input.state();

    if (reading != _lastReading) {
      _lastDebounceTime = now;
      _lastReading      = reading;
    }

    if ((uint32_t)(now - _lastDebounceTime) < _debounceTime) { return; }

    if (reading != _stableState) {
      _stableState = reading;
      handleStableChange(now);
    }

    handleHold(now);
    handleClickTimeout(now);
  }

  Button::Event Button::poll() {
    Button::Event event = _event;

    _event = Button::Event::None;
    return event;
  }

  bool Button::consume(Event event) {
    if (_event != event) { return false; }

    _event = Event::None;
    return true;
  }

  void Button::handleStableChange(uint32_t now) {
    if (_stableState) {
      /* PRESS */
      _pressedTime = now;
      _holdFired   = false;

      if (_state == State::WaitingMulti && (uint32_t)(now - _lastReleaseTime) <= _multiClickTime) {
        if (_clickCount < 4) { _clickCount++; }
      } else {
        _clickCount = 1;
      }

      _event = Event::Press;
      _state = State::Pressed;

    } else {
      /* RELEASE */
      _event = Event::Release;

      if (_state == State::Held) {
        resetClicks();
        _state = State::Idle;
        return;
      }

      _lastReleaseTime = now;

      _state = State::WaitingMulti;
    }
  }

  void Button::handleHold(uint32_t now) {
    if (_state != State::Pressed || _holdFired) { return; }

    if ((uint32_t)(now - _pressedTime) >= _holdTime) {
      _event     = Event::Hold;
      _holdFired = true;
      resetClicks();
      _state = State::Held;
    }
  }

  void Button::handleClickTimeout(uint32_t now) {
    if (_state != State::WaitingMulti) { return; }

    if ((uint32_t)(now - _lastReleaseTime) <= _multiClickTime) { return; }

    switch (_clickCount) {
      case 1: _event = Event::Click; break;
      case 2: _event = Event::DoubleClick; break;
      case 3: _event = Event::TripleClick; break;
      case 4: _event = Event::QuadrupleClick; break;
      default: break;
    }

    resetClicks();
    _state = State::Idle;
  }

} // namespace Felix8A
