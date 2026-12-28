// LAF Base Library
// Copyright (c) 2026-present Igara Studio S.A.
//
// This file is released under the terms of the MIT license.
// Read LICENSE.txt for more information.

#ifndef BASE_X11_XINPUT_H_INCLUDED
#define BASE_X11_XINPUT_H_INCLUDED
#pragma once

#if !LAF_LINUX
  #error This header file can be used only on Unix platforms
#endif

#include "base/dll.h"

#include <X11/extensions/XInput.h>

namespace base::x11 {

class Xlib;

class Xinput {
public:
  ~Xinput();

  void load(Xlib* x11, ::Display* display);
  void unload(::Display* display);

#undef LAF_XINPUT_FUNC
#define LAF_XINPUT_FUNC(name, proto)                                                               \
  using name##_Func = proto;                                                                       \
  name##_Func name
#include "base/x11/xinput_funcs.h"

protected:
  dll handle() { return m_lib; }

  virtual void onLoad(::Display* display) {}
  virtual void onUnload(::Display* display) {}

private:
  dll m_lib = nullptr;
};

} // namespace base::x11

#endif
