// LAF OS Library
// Copyright (C) 2020-present  Igara Studio S.A.
// Copyright (C) 2016-2018  David Capello
//
// This file is released under the terms of the MIT license.
// Read LICENSE.txt for more information.

#ifndef OS_X11_X11_INCLUDED
#define OS_X11_X11_INCLUDED
#pragma once

#include "base/debug.h"
#include "base/x11/xlib.h"
#include "gfx/color_space.h" // Include here avoid error with None
#include "os/event_queue.h"
#include "os/x11/monitor.h"

#include <memory>

namespace base::x11 {
class Xcursor;
class Xrandr;
} // namespace base::x11

namespace os {

class XInput;

class X11 : public base::x11::Xlib {
  static std::unique_ptr<X11> m_instance;

public:
  static X11* instance();

  X11();
  ~X11();

  ::Display* display() const { return m_display; }
  ::XIM xim() const { return m_xim; }
  XInput* xinput();
  base::x11::Xcursor* xcursor();
  base::x11::Xrandr* xrandr();
  MonitorsX11* monitors();

private:
  ::Display* m_display = nullptr;
  ::XIM m_xim;
  std::unique_ptr<XInput> m_xinput;
  std::unique_ptr<base::x11::Xcursor> m_xcursor;
  std::unique_ptr<base::x11::Xrandr> m_xrandr;
  std::unique_ptr<MonitorsX11> m_monitors;

  static int error_handler(Display* display, XErrorEvent* ev);
};

} // namespace os

#endif
