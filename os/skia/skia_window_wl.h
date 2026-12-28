// LAF OS Library
// Copyright (C) 2026-present  Igara Studio S.A.
//
// This file is released under the terms of the MIT license.
// Read LICENSE.txt for more information.

#ifndef OS_SKIA_SKIA_WINDOW_WL_INCLUDED
#define OS_SKIA_SKIA_WINDOW_WL_INCLUDED
#pragma once

#include "base/disable_copying.h"
#include "os/skia/skia_window_base.h"
#include "os/wl/window.h"

namespace os {

class SkiaWindowWl : public SkiaWindowBase<WindowWl> {
public:
  SkiaWindowWl(const WindowSpec& spec);

private:
  DISABLE_COPYING(SkiaWindowWl);
};

} // namespace os

#endif
