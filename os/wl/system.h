// LAF OS Library
// Copyright (C) 2026-present  Igara Studio S.A.
//
// This file is released under the terms of the MIT license.
// Read LICENSE.txt for more information.

#ifndef OS_WL_SYSTEM_H_INCLUDED
#define OS_WL_SYSTEM_H_INCLUDED
#pragma once

#include "os/common/system.h"

namespace os {

class SystemWl : public CommonSystem {
public:
  static Ref<SystemWl> instance() { return Ref<SystemWl>(System::instance()); }

  SystemWl();
  ~SystemWl();

  Type type() const override { return Type::Wayland; }
};

} // namespace os

#endif
