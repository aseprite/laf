// LAF OS Library
// Copyright (C) 2026-present  Igara Studio S.A.
//
// This file is released under the terms of the MIT license.
// Read LICENSE.txt for more information.

#ifdef HAVE_CONFIG_H
  #include "config.h"
#endif

#include "os/skia/skia_window_wl.h"

namespace os {

SkiaWindowWl::SkiaWindowWl(const WindowSpec& spec) : SkiaWindowBase<WindowWl>(spec)
{
  initColorSpace();
  initSurface();
}

} // namespace os
