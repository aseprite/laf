// LAF OS Library
// Copyright (C) 2026-present  Igara Studio S.A.
//
// This file is released under the terms of the MIT license.
// Read LICENSE.txt for more information.

#ifndef OS_COMMON_SYSTEM_PROXY_H
#define OS_COMMON_SYSTEM_PROXY_H
#pragma once

#include "os/system.h"

namespace os {

class SystemProxy : public System {
public:
  void setSubsystem(const SystemRef& sub) { m_sub = sub; }

  Type type() const override { return m_sub->type(); }
  void destroyInstance() override { m_sub->destroyInstance(); }

  const std::string& appName() const override { return m_sub->appName(); }
  void setAppName(const std::string& appName) override { m_sub->setAppName(appName); }
  void setAppMode(AppMode appMode) override { m_sub->setAppMode(appMode); }

  void markCliFileAsProcessed(const std::string& cliFile) override
  {
    m_sub->markCliFileAsProcessed(cliFile);
  }

  void finishLaunching() override { m_sub->finishLaunching(); }
  void activateApp() override { m_sub->activateApp(); }
  Capabilities capabilities() const override { return m_sub->capabilities(); }

  void setTabletOptions(const TabletOptions& opts) override
  {
    return m_sub->setTabletOptions(opts);
  }
  TabletOptions tabletOptions() const override { return m_sub->tabletOptions(); }

  Logger* logger() override { return m_sub->logger(); }
  Menus* menus() override { return m_sub->menus(); }
  EventQueue* eventQueue() override { return m_sub->eventQueue(); }

  ScreenRef primaryScreen() override { return m_sub->primaryScreen(); }
  void listScreens(ScreenList& screens) override { return m_sub->listScreens(screens); }

  Window* defaultWindow() override { return m_sub->defaultWindow(); }
  WindowRef makeWindow(const WindowSpec& spec) override { return m_sub->makeWindow(spec); }

  Ref<Surface> makeSurface(int width, int height, const os::ColorSpaceRef& colorSpace) override
  {
    return m_sub->makeSurface(width, height, colorSpace);
  }

#if CLIP_ENABLE_IMAGE
  Ref<Surface> makeSurface(const clip::image& image) override { return m_sub->makeSurface(image); }
#endif
  Ref<Surface> makeRgbaSurface(int width, int height, const os::ColorSpaceRef& colorSpace) override
  {
    return m_sub->makeRgbaSurface(width, height, colorSpace);
  }

  Ref<Surface> makeSubsetSurface(const Ref<Surface>& source, const gfx::Rect& bounds) override
  {
    return m_sub->makeSubsetSurface(source, bounds);
  }

  Ref<Surface> loadSurface(const char* filename) override { return m_sub->loadSurface(filename); }
  Ref<Surface> loadRgbaSurface(const char* filename) override
  {
    return m_sub->loadRgbaSurface(filename);
  }

  Ref<Cursor> makeCursor(const Surface* surface, const gfx::Point& focus, const int scale) override
  {
    return m_sub->makeCursor(surface, focus, scale);
  }

  bool isKeyPressed(KeyScancode scancode) override { return m_sub->isKeyPressed(scancode); }
  void resetKeyPressed() override { m_sub->resetKeyPressed(); }
  KeyModifiers keyModifiers() override { return m_sub->keyModifiers(); }
  int getUnicodeFromScancode(KeyScancode scancode) override
  {
    return m_sub->getUnicodeFromScancode(scancode);
  }

  void setTextInput(bool state, const gfx::Point& screenCaretPos) override
  {
    m_sub->setTextInput(state, screenCaretPos);
  }
  gfx::Point mousePosition() const override { return m_sub->mousePosition(); }
  void setMousePosition(const gfx::Point& screenPosition) override
  {
    m_sub->setMousePosition(screenPosition);
  }

  gfx::Color getColorFromScreen(const gfx::Point& screenPosition) const override
  {
    return m_sub->getColorFromScreen(screenPosition);
  }

  void listColorSpaces(std::vector<os::ColorSpaceRef>& list) override
  {
    return m_sub->listColorSpaces(list);
  }
  os::ColorSpaceRef makeColorSpace(const gfx::ColorSpaceRef& colorSpace) override
  {
    return m_sub->makeColorSpace(colorSpace);
  }
  Ref<ColorSpaceConversion> convertBetweenColorSpace(const os::ColorSpaceRef& src,
                                                     const os::ColorSpaceRef& dst) override
  {
    return m_sub->convertBetweenColorSpace(src, dst);
  }

  void setWindowsColorSpace(const os::ColorSpaceRef& cs) override
  {
    m_sub->setWindowsColorSpace(cs);
  }
  os::ColorSpaceRef windowsColorSpace() override { return m_sub->windowsColorSpace(); }

#if LAF_WINDOWS
  void setWintabDelegate(void* delegate) override { m_sub->setWintabDelegate(delegate); }
#endif

  std::unique_ptr<GpuContext> makePlatformGpuContext() override
  {
    return m_sub->makePlatformGpuContext();
  }

private:
  SystemRef m_sub = nullptr;
};

} // namespace os

#endif
