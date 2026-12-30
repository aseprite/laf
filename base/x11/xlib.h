// LAF Base Library
// Copyright (c) 2026-present Igara Studio S.A.
//
// This file is released under the terms of the MIT license.
// Read LICENSE.txt for more information.

#ifndef BASE_X11_XLIB_H_INCLUDED
#define BASE_X11_XLIB_H_INCLUDED
#pragma once

#if !LAF_LINUX
  #error This header file can be used only on Unix platforms
#endif

#include "base/dll.h"

#include <X11/X.h>
#include <X11/Xatom.h>
#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <X11/keysym.h>

// Use X11_None as None replacement
#undef None
#define X11_None 0L

namespace base::x11 {

class Xlib {
public:
  Xlib();
  ~Xlib();

#undef LAF_XLIB_FUNC
#define LAF_XLIB_FUNC(name, proto)                                                                 \
  using name##_Func = proto;                                                                       \
  name##_Func name
#include "base/x11/xlib_funcs.h"

private:
  dll m_lib = nullptr;
};

} // namespace base::x11

#endif
