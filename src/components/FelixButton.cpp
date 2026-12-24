#include "FelixButton.h"

namespace Felix8A {

  Button::Button(uint8_t pin, bool activeLow, uint16_t debounceTime)
      : _input(pin, activeLow), _debounceTime(debounceTime) {}

  void Button::begin(bool usePullup) {
    _input.begin(usePullup);

    // _stableState = _input.read();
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

    if ((now - _lastDebounceTime) < _debounceTime) { return; }

    if (reading != _stableState) {
      _stableState = reading;
      handleStableChange(now);
    }

    handleHold(now);
    handleClickTimeout(now);
  }

  void Button::handleStableChange(uint32_t now) {
    if (_stableState) {
      /* PRESS */
      _pressedTime = now;
      _holdFired   = false;

      if (_state == State::WaitingMulti && (uint32_t)(now - _lastReleaseTime) <= _multiClickTime) {
        // _clickCount++;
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
      _state           = State::WaitingMulti;
    }
  }

  void Button::handleHold(uint32_t now) {
    if (_state == State::Pressed && !_holdFired && (now - _pressedTime) >= _holdTime) {
      _event     = Event::Hold;
      _holdFired = true;
      resetClicks();
      _state = State::Held;
    }
  }

  void Button::handleClickTimeout(uint32_t now) {
    if (_state == State::WaitingMulti && (now - _lastReleaseTime) > _multiClickTime) {

      if (_clickCount == 1) {
        _event = Event::Click;
      } else if (_clickCount == 2) {
        _event = Event::DoubleClick;
      } else if (_clickCount == 3) {
        _event = Event::TripleClick;
      } else if (_clickCount >= 4) {
        _event = Event::QuadrupleClick;
      }

      resetClicks();
      _state = State::Idle;
    }
  }

} // namespace Felix8A
