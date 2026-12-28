// LAF OS Library
// Copyright (C) 2020-2024  Igara Studio S.A.
//
// This file is released under the terms of the MIT license.
// Read LICENSE.txt for more information.

#ifdef HAVE_CONFIG_H
  #include "config.h"
#endif

#include "os/x11/xinput.h"

#include "base/log.h"
#include "base/string.h"
#include "os/system.h"
#include "os/x11/x11.h"

#include <cstring>

namespace os {

void XInput::onLoad(::Display* display)
{
  int ndevices = 0;
  auto* devices = XListInputDevices(display, &ndevices);
  if (!devices)
    return;

  auto system = System::instance();
  ASSERT(system);
  if (!system)
    return;

  auto* x11 = X11::instance();
  ASSERT(x11);
  if (!x11)
    return;

  std::string userDefinedTablet = system->tabletOptions().detectStylusPattern;
  if (!userDefinedTablet.empty())
    userDefinedTablet = base::string_to_lower(userDefinedTablet);

  std::string devName;
  for (int i = 0; i < ndevices; ++i) {
    XDeviceInfo* devInfo = devices + i;
    if (!devInfo->name)
      continue;

    // Some devices has "stylus" and others "STYLUS".
    devName = base::string_to_lower(devInfo->name);

    PointerType pointerType;
    if (std::strstr(devName.c_str(), "stylus") ||
        // Some devices has "Tablet Pen", others "PenTablet Pen",
        // this case cover both:
        std::strstr(devName.c_str(), "tablet pen") ||
        // Generic driver for stylus with external monitors?
        std::strstr(devName.c_str(), "tablet monitor pen") ||
        // Detect old Wacom Bamboo devices
        std::strstr(devName.c_str(), "wacom bamboo connect pen pen") ||
        // Detect user-defined strings
        (!userDefinedTablet.empty() && std::strstr(devName.c_str(), userDefinedTablet.c_str()))) {
      pointerType = PointerType::Pen;
    }
    // It can be "eraser", or "Tablet Eraser", or "PenTablet
    // Eraser", etc. Anything with "eraser" word should work.
    else if (std::strstr(devName.c_str(), "eraser")) {
      pointerType = PointerType::Eraser;
    }
    else
      continue;

    auto* p = (uint8_t*)devInfo->inputclassinfo;
    for (int j = 0; j < devInfo->num_classes; ++j, p += ((XAnyClassPtr)p)->length) {
      if (((XAnyClassPtr)p)->c_class != ValuatorClass)
        continue;

      auto* valuator = (XValuatorInfoPtr)p;
      // Only for devices with 3 or more axes (axis 0 is X, 1 is Y,
      // and 2 is the pressure).
      if (valuator->num_axes < 3)
        continue;

      Info info;
      info.pointerType = pointerType;
      info.minPressure = valuator->axes[2].min_value;
      info.maxPressure = valuator->axes[2].max_value;

      XDevice* device = XOpenDevice(display, devInfo->id);
      if (!device)
        continue;

      XEventClass eventClass;
      int eventType;

      DeviceButtonPress(device, eventType, eventClass);
      addEvent(eventType, eventClass, Event::MouseDown);

      DeviceButtonRelease(device, eventType, eventClass);
      addEvent(eventType, eventClass, Event::MouseUp);

      DeviceMotionNotify(device, eventType, eventClass);
      addEvent(eventType, eventClass, Event::MouseMove);

      m_info[device->device_id] = info;
      m_openDevices.push_back(device);
    }
  }

  XFreeDeviceList(devices);
}

void XInput::onUnload(::Display* display)
{
  for (XDevice* dev : m_openDevices)
    XCloseDevice(display, dev);
  m_openDevices.clear();
}

void XInput::selectExtensionEvents(::Display* display, ::Window window)
{
  if (!handle())
    return;

  ASSERT(XSelectExtensionEvent);
  XSelectExtensionEvent(display, window, m_eventClasses.data(), int(m_eventClasses.size()));
}

bool XInput::handleExtensionEvent(const XEvent& xevent)
{
  return (xevent.type >= 0 && xevent.type < int(m_eventTypes.size()) &&
          m_eventTypes[xevent.type] != Event::None);
}

void XInput::convertExtensionEvent(const XEvent& xevent, Event& ev, int scale, Time& time)
{
  ev.setType(m_eventTypes[xevent.type]);

  gfx::Point pos;
  KeyModifiers modifiers = kKeyNoneModifier;
  const Event::MouseButton button = Event::NoneButton;
  XID deviceid;
  int pressure;

  switch (ev.type()) {
    case Event::MouseDown:
    case Event::MouseUp:   {
      const auto* button = (const XDeviceButtonEvent*)&xevent;
      time = button->time;
      deviceid = button->deviceid;
      pos.x = button->x / scale;
      pos.y = button->y / scale;
      modifiers = get_modifiers_from_x(button->state);
      pressure = button->axis_data[2];
      ev.setButton(get_mouse_button_from_x(button->button));
      break;
    }

    case Event::MouseMove: {
      const auto* motion = (const XDeviceMotionEvent*)&xevent;
      time = motion->time;
      deviceid = motion->deviceid;
      pos.x = motion->x / scale;
      pos.y = motion->y / scale;
      modifiers = get_modifiers_from_x(motion->state);
      pressure = motion->axis_data[2];
      break;
    }

    default: ASSERT(false); break;
  }

  ev.setModifiers(modifiers);
  ev.setPosition(pos);

  auto it = m_info.find(deviceid);
  ASSERT(it != m_info.end());
  if (it != m_info.end()) {
    const auto& info = it->second;
    if (info.minPressure != info.maxPressure) {
      ev.setPressure(float(pressure - info.minPressure) /
                     float(info.maxPressure - info.minPressure));
    }
    ev.setPointerType(info.pointerType);
  }
}

void XInput::addEvent(int type, XEventClass eventClass, Event::Type ourEventype)
{
  if (!type || !eventClass)
    return;

  m_eventClasses.push_back(eventClass);

  if (type >= 0 && type < 256) {
    if (type >= m_eventTypes.size())
      m_eventTypes.resize(type + 1, Event::None);
    m_eventTypes[type] = ourEventype;
  }
}

} // namespace os
