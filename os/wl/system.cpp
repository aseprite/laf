// LAF OS Library
// Copyright (C) 2026-present  Igara Studio S.A.
//
// This file is released under the terms of the MIT license.
// Read LICENSE.txt for more information.

#ifdef HAVE_CONFIG_H
  #include "config.h"
#endif

#include "os/wl/system.h"

namespace os {

SystemWl::SystemWl()
{
}

SystemWl::~SystemWl()
{
  destroyInstance();
}

SystemRef System::makeWayland()
{
#if 1 // TODO impl SystemWl
  return nullptr;
#else
  return make_ref<SystemWl>();
#endif
}

} // namespace os
