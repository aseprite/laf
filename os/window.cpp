// LAF OS Library
// Copyright (C) 2019-present  Igara Studio S.A.
//
// This file is released under the terms of the MIT license.
// Read LICENSE.txt for more information.

#ifdef HAVE_CONFIG_H
  #include "config.h"
#endif

#include "os/window.h"

#include "gfx/rect.h"
#include "gfx/region.h"
#include "os/event.h"
#include "os/event_queue.h"
#include "os/system.h"

namespace os {

int Window::width() const
{
  return clientSize().w;
}

int Window::height() const
{
  return clientSize().h;
}

gfx::Rect Window::bounds() const
{
  return gfx::Rect(clientSize());
}

void Window::invalidate()
{
  invalidateRegion(gfx::Region(bounds()));
}

bool Window::setCursor(NativeCursor cursor)
{
  m_nativeCursor = cursor;
  return onSetCursor(cursor);
}

bool Window::setCursor(const CursorRef& cursor)
{
  return onSetCursor(cursor);
}

gfx::Point Window::pointToScreen(const gfx::Point& clientPosition) const
{
  gfx::Point res = clientPosition;
  res *= scale();
  res += contentRect().origin();
  return res;
}

gfx::Point Window::pointFromScreen(const gfx::Point& screenPosition) const
{
  gfx::Point res = screenPosition;
  res -= contentRect().origin();
  res /= scale();
  return res;
}

void Window::queueEvent(os::Event& ev)
{
  onQueueEvent(ev);
}

os::ColorSpaceRef Window::colorSpace() const
{
  auto system = System::instance();
  ASSERT(system);
  if (!system)
    return nullptr;

  if (auto defaultCS = system->windowsColorSpace())
    return defaultCS;

  return nullptr;
}

void Window::setDragTarget(DragTarget* delegate)
{
  m_dragTarget = delegate;
  onSetDragTarget();
}

void Window::notifyDragEnter(os::DragEvent& ev)
{
  onDragEnter(ev);
}

void Window::notifyDrag(os::DragEvent& ev)
{
  onDrag(ev);
}

void Window::notifyDragLeave(os::DragEvent& ev)
{
  onDragLeave(ev);
}

void Window::notifyDrop(os::DragEvent& ev)
{
  onDrop(ev);
}

void Window::notifyMoving()
{
  onMoving();
}

void Window::onMoving()
{
  // If the native handle or the surface aren't yet created we avoid
  // calling the handleWindowMoving() function.
  if (!nativeHandle() || !surface())
    return;

  SystemRef system = System::instance();
  ASSERT(system);
  if (system && system->handleWindowMoving)
    system->handleWindowMoving(this);
}

void Window::onDragEnter(os::DragEvent& ev)
{
  if (m_dragTarget)
    m_dragTarget->dragEnter(ev);
}

void Window::onDrag(os::DragEvent& ev)
{
  if (m_dragTarget)
    m_dragTarget->drag(ev);
}

void Window::onDragLeave(os::DragEvent& ev)
{
  if (m_dragTarget)
    m_dragTarget->dragLeave(ev);
}

void Window::onDrop(os::DragEvent& ev)
{
  if (m_dragTarget)
    m_dragTarget->drop(ev);
}

void Window::onQueueEvent(Event& ev)
{
  // Some events are used more than one time (e.g. to send MouseEnter
  // and then MouseMove).
  if (!ev.window())
    ev.setWindow(AddRef(this));
  else {
    ASSERT(ev.window().get() == this);
  }

  os::queue_event(ev);
}

} // namespace os
