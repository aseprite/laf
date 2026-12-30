#ifndef OS_X11_MONITOR_INCLUDED
#define OS_X11_MONITOR_INCLUDED
#pragma once

#include "base/x11/xlib.h"
#include "base/x11/xrandr.h"
#include "gfx/fwd.h"
#include "os/screen.h"

#include <memory>

namespace os {

struct MonitorCloser {
  void operator()(XRRMonitorInfo* monitors) const noexcept;
};

using unique_monitors_ptr = std::unique_ptr<XRRMonitorInfo, MonitorCloser>;

class MonitorsX11 {
public:
  MonitorsX11();

  int numMonitors() const;
  const XRRMonitorInfo& monitorInfo(int monitorNum) const;

  ScreenRef nearestMonitorOf(const gfx::Rect& frame) const;

private:
  int m_numMonitors = 0;
  unique_monitors_ptr m_monitors;
};

} // namespace os

#endif // OS_X11_MONITOR_INCLUDED
