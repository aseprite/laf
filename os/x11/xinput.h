// LAF OS Library
// Copyright (C) 2020-2022  Igara Studio S.A.
//
// This file is released under the terms of the MIT license.
// Read LICENSE.txt for more information.

#ifndef OS_X11_XINPUT_INCLUDED
#define OS_X11_XINPUT_INCLUDED
#pragma once

#include "base/x11/xinput.h"
#include "base/x11/xlib.h"

#include "os/event.h"
#include "os/x11/keys.h"
#include "os/x11/mouse.h"

#include <map>
#include <vector>

namespace os {

class XInput : public base::x11::Xinput {
public:
  void selectExtensionEvents(::Display* display, ::Window window);
  bool handleExtensionEvent(const XEvent& xevent);
  void convertExtensionEvent(const XEvent& xevent, Event& ev, int scale, Time& time);

private:
  void onLoad(::Display* display) override;
  void onUnload(::Display* display) override;
  void addEvent(int type, XEventClass eventClass, Event::Type ourEventype);

  struct Info {
    PointerType pointerType;
    int minPressure = 0;
    int maxPressure = 1000;
  };

  std::vector<XDevice*> m_openDevices;
  std::map<XID, Info> m_info;
  std::vector<XEventClass> m_eventClasses;
  std::vector<Event::Type> m_eventTypes;
};

} // namespace os

#endif
