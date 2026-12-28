// LAF Base Library
// Copyright (c) 2026-present Igara Studio S.A.
//
// This file is released under the terms of the MIT license.
// Read LICENSE.txt for more information.

#ifdef HAVE_CONFIG_H
  #include "config.h"
#endif

#include "base/x11/xinput.h"

#include "base/x11/xlib.h"

#include <stdexcept>

namespace base::x11 {

Xinput::~Xinput()
{
  if (m_lib)
    base::unload_dll(m_lib);
}

void Xinput::load(Xlib* x11, ::Display* display)
{
  int majorOpcode;
  int firstEvent;
  int firstError;

  // Check that the XInputExtension is available.
  if (!x11->XQueryExtension(display, "XInputExtension", &majorOpcode, &firstEvent, &firstError))
    return;

  m_lib = base::load_dll("libXi.so");
  if (!m_lib)
    m_lib = base::load_dll("libXi.so.6");
  if (!m_lib)
    throw std::runtime_error("Cannot load libXi.so library");

  bool fail = false;
#undef LAF_XINPUT_FUNC
#define LAF_XINPUT_FUNC(name, proto)                                                               \
  name = base::get_dll_proc<name##_Func>(m_lib, #name);                                            \
  if (!name)                                                                                       \
  fail = true
#include "base/x11/xinput_funcs.h"

  if (fail)
    throw std::runtime_error("Cannot load libXi.so functions");

  onLoad(display);
}

void Xinput::unload(::Display* display)
{
  if (!m_lib)
    return;

  onUnload(display);
}

} // namespace base::x11
