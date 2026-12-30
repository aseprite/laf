// LAF Base Library
// Copyright (c) 2026-present Igara Studio S.A.
//
// This file is released under the terms of the MIT license.
// Read LICENSE.txt for more information.

#ifndef BASE_X11_XRANDR_H_INCLUDED
#define BASE_X11_XRANDR_H_INCLUDED
#pragma once

#if !LAF_LINUX
  #error This header file can be used only on Unix platforms
#endif

#include "base/dll.h"

#include <X11/extensions/Xrandr.h>

namespace base::x11 {

class Xrandr {
public:
  Xrandr();
  ~Xrandr();

#undef LAF_XRANDR_FUNC
#define LAF_XRANDR_FUNC(name, proto)                                                               \
  using name##_Func = proto;                                                                       \
  name##_Func name
#include "base/x11/xrandr_funcs.h"

private:
  dll m_lib = nullptr;
};

} // namespace base::x11

#endif
