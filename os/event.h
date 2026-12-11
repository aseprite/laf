// LAF OS Library
// Copyright (C) 2019-present  Igara Studio S.A.
// Copyright (C) 2012-2018  David Capello
//
// This file is released under the terms of the MIT license.
// Read LICENSE.txt for more information.

#ifndef OS_EVENT_H_INCLUDED
#define OS_EVENT_H_INCLUDED
#pragma once

#include "base/codepoint.h"
#include "base/ints.h"
#include "base/paths.h"
#include "gfx/point.h"
#include "gfx/size.h"
#include "os/keys.h"
#include "os/pointer_type.h"
#include "os/window.h"

#include <functional>
#include <string>

#pragma push_macro("None")
#undef None // Undefine the X11 None macro

namespace os {

class Event {
public:
  enum Type : uint8_t {
    None,

    // When the application is activated/deactivated.
    AppEnter,
    AppLeave,

    // macOS: When the Quit option is selected from the popup menu
    // of the app icon in the dock bar.
    CloseApp,

    // When the window is activated/deactivated for keyboard input.
    WindowEnter,
    WindowLeave,

    // When the X is pressed in the current window.
    CloseWindow,

    // When the window is resized/maximized/restored (any time the
    // client area size of the window changes)
    ResizeWindow,

    // Some files are dropped in the window
    DropFiles,

    // Common mouse events
    MouseEnter,
    MouseLeave,
    MouseMove,
    MouseDown,
    MouseUp,
    MouseWheel,
    MouseDoubleClick,

    // A key is pressed (or is autorepeated if the key is kept pressed)
    KeyDown,

    // A key is released
    KeyUp,

    // Pinch gesture with fingers to zoom in/out
    TouchMagnify,

    // Rotate gesture with fingers
    TouchRotate,

    // Call a function from the UI message loop
    Callback,
  };

  enum class Phase : uint8_t {
    None = 0,
    Began = 1 << 0,
    Stationary = 1 << 1,
    Changed = 1 << 2,
    Ended = 1 << 3,
    Cancelled = 1 << 4,
    MayBegin = 1 << 5,
  };

  enum MouseButton : uint8_t {
    NoneButton,
    LeftButton,
    RightButton,
    MiddleButton,
    X1Button,
    X2Button,
  };

  Event() {}

  Type type() const { return m_type; }
  const WindowRef& window() const { return m_window; }
  const base::paths& files() const { return m_files; }
  // TODO Rename this to virtualKey(), which is the real
  // meaning. Then we need another kind of "scan code" with the
  // position in the keyboard, which might be useful to identify
  // keys by its position (e.g. WASD keys in other keyboard
  // layouts).
  KeyScancode scancode() const { return m_scancode; }
  KeyModifiers modifiers() const { return m_modifiers; }
  base::codepoint_t unicodeChar() const { return m_unicodeChar; }
  std::string unicodeCharAsUtf8() const;
  bool isDeadKey() const { return m_isDead; }
  int repeat() const { return m_repeat; }
  gfx::Point position() const { return m_position; }
  gfx::Point wheelDelta() const { return m_wheelDelta; }

  // We suppose that if we are receiving precise scrolling deltas,
  // it means that the user is using a touch-like surface (trackpad,
  // magic mouse scrolling, touch wacom tablet, etc.)
  bool preciseWheel() const { return m_preciseWheel; }

  Phase phase() const { return m_phase; }
  PointerType pointerType() const { return m_pointerType; }
  MouseButton button() const { return m_button; }
  float magnification() const { return m_scalar; }
  float rotation() const { return m_scalar; }
  float pressure() const { return m_pressure; }

  void setType(Type type) { m_type = type; }
  void setWindow(const WindowRef& window) { m_window = window; }
  void setFiles(const base::paths& files) { m_files = files; }
  void setCallback(std::function<void()>&& func) { m_callback = std::move(func); }

  void setScancode(const KeyScancode scancode) { m_scancode = scancode; }
  void setModifiers(const KeyModifiers modifiers) { m_modifiers = modifiers; }
  void setUnicodeChar(const base::codepoint_t unicodeChar) { m_unicodeChar = unicodeChar; }
  void setDeadKey(const bool state) { m_isDead = state; }
  void setRepeat(const int repeat) { m_repeat = repeat; }
  void setPosition(const gfx::Point& pos) { m_position = pos; }
  void setWheelDelta(const gfx::Point& delta) { m_wheelDelta = delta; }
  void setPreciseWheel(const bool precise) { m_preciseWheel = precise; }
  void setPhase(const Phase phase) { m_phase = phase; }
  void setPointerType(const PointerType pointerType) { m_pointerType = pointerType; }
  void setButton(const MouseButton button) { m_button = button; }
  void setMagnification(const float magnification) { m_scalar = magnification; }
  void setRotation(const float rotation) { m_scalar = rotation; }
  void setPressure(const float pressure) { m_pressure = pressure; }

  void execCallback()
  {
    if (m_callback)
      m_callback();
  }

private:
  Type m_type = Type::None;
  Phase m_phase = Phase::None;

  PointerType m_pointerType = PointerType::Unknown;
  MouseButton m_button = MouseButton::NoneButton;
  KeyScancode m_scancode = kKeyNil;
  KeyModifiers m_modifiers = kKeyUninitializedModifier;
  base::codepoint_t m_unicodeChar = 0;
  int m_repeat = 0; // repeat=0 means the first time the key is pressed
  bool m_isDead = false;
  bool m_preciseWheel = false;

  // "magnification" value for TouchMagnify event, or "rotation" for TouchRotate
  float m_scalar = 0.0f;

  // Pressure of stylus used in mouse-like events
  float m_pressure = 0.0f;

  WindowRef m_window;
  base::paths m_files;
  std::function<void()> m_callback;
  gfx::Point m_position;
  gfx::Point m_wheelDelta;
};

} // namespace os

#pragma pop_macro("None")

#endif
