// LAF OS Library
// Copyright (C) 2021-present  Igara Studio S.A.
// Copyright (C) 2016  David Capello
//
// This file is released under the terms of the MIT license.
// Read LICENSE.txt for more information.

#ifndef OS_X11_SYSTEM_H
#define OS_X11_SYSTEM_H
#pragma once

#include "base/x11/xlib.h"
#include "os/common/system.h"
#include "os/x11/keys.h"
#include "os/x11/screen.h"
#include "os/x11/x11.h"

namespace os {

class SystemX11 : public CommonSystem {
public:
  static Ref<SystemX11> instance() { return Ref<SystemX11>(System::instance()); }

  SystemX11();
  ~SystemX11();

  Type type() const override { return Type::X11; }

  void setTabletOptions(const TabletOptions& options) override { m_tabletOptions = options; }
  TabletOptions tabletOptions() const override { return m_tabletOptions; }

  bool isKeyPressed(KeyScancode scancode) override { return x11_is_key_pressed(scancode); }
  void resetKeyPressed() override {}

  int getUnicodeFromScancode(KeyScancode scancode) override
  {
    return x11_get_unicode_from_scancode(scancode);
  }

  CursorRef getNativeCursor(NativeCursor cursor);
  CursorRef makeCursor(const Surface* surface, const gfx::Point& focus, const int scale) override;

  gfx::Point mousePosition() const override;
  void setMousePosition(const gfx::Point& screenPosition) override;
  gfx::Color getColorFromScreen(const gfx::Point& screenPosition) const override;

  ScreenRef primaryScreen() override;
  void listScreens(ScreenList& list) override;

  std::unique_ptr<GpuContext> makePlatformGpuContext() override;

private:
  TabletOptions m_tabletOptions;
};

} // namespace os

#endif
