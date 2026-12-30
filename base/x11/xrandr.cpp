// LAF Base Library
// Copyright (c) 2026-present Igara Studio S.A.
//
// This file is released under the terms of the MIT license.
// Read LICENSE.txt for more information.

#ifdef HAVE_CONFIG_H
  #include "config.h"
#endif

#include "base/x11/xrandr.h"

#include <stdexcept>

namespace base::x11 {

Xrandr::Xrandr()
{
  m_lib = base::load_dll("libXrandr.so");
  if (!m_lib)
    m_lib = base::load_dll("libXrandr.so.2");

  if (!m_lib)
    throw std::runtime_error("Cannot load libXrandr.so library");

  bool fail = false;
#undef LAF_XRANDR_FUNC
#define LAF_XRANDR_FUNC(name, proto)                                                               \
  name = base::get_dll_proc<name##_Func>(m_lib, #name);                                            \
  if (!name)                                                                                       \
  fail = true
#include "base/x11/xrandr_funcs.h"

  if (fail)
    throw std::runtime_error("Cannot load libXrandr.so functions");
}

Xrandr::~Xrandr()
{
  if (m_lib)
    base::unload_dll(m_lib);
}

} // namespace base::x11
