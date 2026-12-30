// LAF OS Library
// Copyright (c) 2024-present  Igara Studio S.A.
//
// This file is released under the terms of the MIT license.
// Read LICENSE.txt for more information.

#ifdef HAVE_CONFIG_H
  #include "config.h"
#endif

#include "os/skia/skia_system.h"

#include "os/skia/skia_surface.h"

#if LAF_WINDOWS
  #include "os/skia/skia_window_win.h"
#elif LAF_MACOS
  #include "os/skia/skia_window_osx.h"
#elif LAF_LINUX
  #if LAF_WAYLAND
    #include "os/skia/skia_window_wl.h"
  #endif
  #if LAF_X11
    #include "os/skia/skia_window_x11.h"
  #endif
#endif

#include "include/core/SkGraphics.h"

#include <cstdlib>
#include <cstring>

namespace os {

SystemRef System::makeSkia()
{
#if LAF_LINUX
  SystemRef subsystem = nullptr;
  #if LAF_WAYLAND
  if (!subsystem) {
    const char* session = std::getenv("XDG_SESSION_TYPE");
    if (session && std::strcmp(session, "wayland") == 0)
      subsystem = System::makeWayland();
  }
  #endif
  #if LAF_X11
  if (!subsystem)
    subsystem = System::makeX11();
  #endif
#endif

  auto system = make_ref<SkiaSystem>();

#if LAF_LINUX
  if (system && subsystem)
    system->setSubsystem(subsystem);
#endif

  return system;
}

SkiaSystem::SkiaSystem()
{
  SkGraphics::Init();
}

SkiaSystem::~SkiaSystem()
{
  destroyInstance();
}

Capabilities SkiaSystem::capabilities() const
{
  return Capabilities(int(Capabilities::MultipleWindows) | int(Capabilities::CanResizeWindow) |
                      int(Capabilities::WindowScale) | int(Capabilities::CustomMouseCursor) |
                      int(Capabilities::ColorSpaces)
#ifndef LAF_MACOS
                      | int(Capabilities::CanStartWindowResize)
#endif
#if SK_SUPPORT_GPU
                      | int(Capabilities::GpuAccelerationSwitch)
#endif
  );
}

void SkiaSystem::setTabletOptions(const TabletOptions& options)
{
  SkiaSystemBase::setTabletOptions(options);
#if LAF_WINDOWS
  if (auto* window = dynamic_cast<WindowWin*>(defaultWindow())) {
    // TODO notify all windows
    window->onTabletOptionsChange();
  }
#endif
}

os::Window* SkiaSystem::defaultWindow()
{
  return m_defaultWindow;
}

WindowRef SkiaSystem::makeWindow(const WindowSpec& spec)
{
  WindowRef window;

#if LAF_WINDOWS
  window = make_ref<SkiaWindowWin>(spec);
#elif LAF_MACOS
  window = make_ref<SkiaWindowOSX>(spec);
#elif LAF_LINUX
  #if LAF_WAYLAND
  if (!window && type() == Type::Wayland)
    window = make_ref<SkiaWindowWl>(spec);
  #endif
  #if LAF_X11
  if (!window && type() == Type::X11)
    window = make_ref<SkiaWindowX11>(spec);
  #endif
#endif

  if (!m_defaultWindow)
    m_defaultWindow = window.get();
  if (window && m_windowCS)
    window->setColorSpace(m_windowCS);
  return window;
}

SurfaceRef SkiaSystem::makeSurface(int width, int height, const os::ColorSpaceRef& colorSpace)
{
  auto sur = make_ref<SkiaSurface>();
  sur->create(width, height, colorSpace);
  return sur;
}

SurfaceRef SkiaSystem::makeRgbaSurface(int width, int height, const os::ColorSpaceRef& colorSpace)
{
  auto sur = make_ref<SkiaSurface>();
  sur->createRgba(width, height, colorSpace);
  return sur;
}

Ref<Surface> SkiaSystem::makeSubsetSurface(const Ref<Surface>& orig, const gfx::Rect& bounds)
{
  auto sur = make_ref<SkiaSurface>();
  auto* skSurface = static_cast<SkiaSurface*>(orig.get());
  skSurface->bitmap().extractSubset(&sur->bitmap(),
                                    SkIRect::MakeXYWH(bounds.x, bounds.y, bounds.w, bounds.h));
  return sur;
}

void SkiaSystem::setTextInput(bool state, const gfx::Point& screenCaretPos)
{
  if (m_defaultWindow)
    m_defaultWindow->setTextInput(state, screenCaretPos);
}

void SkiaSystem::setWindowsColorSpace(const os::ColorSpaceRef& cs)
{
  m_windowCS = cs;

  if (m_defaultWindow)
    m_defaultWindow->setColorSpace(m_windowCS);

  // TODO change the color space of all windows
}

} // namespace os
