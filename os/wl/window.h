// LAF OS Library
// Copyright (C) 2026-present  Igara Studio S.A.
//
// This file is released under the terms of the MIT license.
// Read LICENSE.txt for more information.

#ifndef OS_WL_WINDOW_H_INCLUDED
#define OS_WL_WINDOW_H_INCLUDED
#pragma once

#include "os/window.h"
#include "os/window_spec.h"

namespace os {

class WindowWl : public Window {
public:
  WindowWl(const WindowSpec& spec);
  ~WindowWl();

  gfx::Size clientSize() const override { return gfx::Size(256, 256); }
  gfx::Rect frame() const override { return gfx::Rect(clientSize()); }
  void setFrame(const gfx::Rect& bounds) override {}
  gfx::Rect contentRect() const override { return frame(); }
  gfx::Rect restoredFrame() const override { return frame(); }

  int scale() const override { return 1; }
  void setScale(int scale) override { onResize(clientSize()); }

  bool isVisible() const override { return false; }
  void setVisible(bool visible) override {}

  void invalidateRegion(const gfx::Region& rgn) override {}

  bool gpuAcceleration() const override { return false; }
  void setGpuAcceleration(bool state) override {}
  void makeCurrent() override {}
  void swapBuffers() override {}

  void activate() override {}
  void maximize() override {}
  void minimize() override {}
  bool isMaximized() const override { return false; }
  bool isMinimized() const override { return false; }

  bool isTransparent() const override { return false; }

  bool isFullscreen() const override { return false; }
  void setFullscreen(bool state) override {}

  std::string title() const override { return {}; }
  void setTitle(const std::string& title) override {}

  bool onSetCursor(NativeCursor cursor) override { return false; }
  bool onSetCursor(const CursorRef& cursor) override { return false; }

  void setMousePosition(const gfx::Point& position) override {}

  void captureMouse() override {}
  void releaseMouse() override {}

  void performWindowAction(WindowAction action, const Event* event = nullptr) override {}

  std::string getLayout() override { return {}; }
  void setLayout(const std::string& layout) override {}

  os::ScreenRef screen() const override { return nullptr; }

  void setColorSpace(const os::ColorSpaceRef& colorSpace) override {}

  NativeHandle nativeHandle() const override { return nullptr; }

protected:
  virtual void onResize(const gfx::Size& sz) = 0;
};

} // namespace os

#endif
