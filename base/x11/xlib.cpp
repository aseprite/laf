// LAF Base Library
// Copyright (c) 2026-present Igara Studio S.A.
//
// This file is released under the terms of the MIT license.
// Read LICENSE.txt for more information.

#ifdef HAVE_CONFIG_H
  #include "config.h"
#endif

#include "base/x11/xlib.h"

#include <stdexcept>

namespace base::x11 {

Xlib::Xlib()
{
  m_lib = base::load_dll("libX11.so");
  if (!m_lib)
    m_lib = base::load_dll("libX11.so.6");
  if (!m_lib)
    throw std::runtime_error("Cannot load libX11.so library");

  bool fail = false;
#undef LAF_XLIB_FUNC
#define LAF_XLIB_FUNC(name, proto)                                                                 \
  name = base::get_dll_proc<name##_Func>(m_lib, #name);                                            \
  if (!name)                                                                                       \
  fail = true
#include "base/x11/xlib_funcs.h"

  if (fail)
    throw std::runtime_error("Cannot load libX11.so functions");
}

Xlib::~Xlib()
{
  if (m_lib)
    base::unload_dll(m_lib);
}

} // namespace base::x11
