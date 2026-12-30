// LAF Base Library
// Copyright (c) 2026-present Igara Studio S.A.
//
// This file is released under the terms of the MIT license.
// Read LICENSE.txt for more information.

#ifndef BASE_X11_XCURSOR_H_INCLUDED
#define BASE_X11_XCURSOR_H_INCLUDED
#pragma once

#if !LAF_LINUX
  #error This header file can be used only on Unix platforms
#endif

#include "base/dll.h"

#include <X11/Xcursor/Xcursor.h>
#include <X11/cursorfont.h>

namespace base::x11 {

class Xcursor {
public:
  Xcursor();
  ~Xcursor();

#undef LAF_XCURSOR_FUNC
#define LAF_XCURSOR_FUNC(name, proto)                                                              \
  using name##_Func = proto;                                                                       \
  name##_Func name
#include "base/x11/xcursor_funcs.h"

private:
  dll m_lib = nullptr;
};

} // namespace base::x11

#endif
