// LAF OS Library
// Copyright (C) 2021-present  Igara Studio S.A.
//
// This file is released under the terms of the MIT license.
// Read LICENSE.txt for more information.

#ifdef HAVE_CONFIG_H
  #include "config.h"
#endif

#include "os/x11/system.h"

#include "base/x11/xcursor.h"
#include "os/gl/gl_context_glx.h"
#include "os/x11/cursor.h"

#include <algorithm>
#include <array>

namespace os {

class XCursorImageX11 {
public:
  ~XCursorImageX11() { reset(); }

  ::XcursorImage* recreate(int w, int h)
  {
    if (m_ximage && m_ximage->width == w && m_ximage->height == h)
      return m_ximage;

    reset();
    auto* xcursor = X11::instance()->xcursor();
    return m_ximage = xcursor->XcursorImageCreate(w, h);
  }

  void reset()
  {
    auto* xcursor = X11::instance()->xcursor();
    if (m_ximage)
      xcursor->XcursorImageDestroy(m_ximage);
    m_ximage = nullptr;
  }

private:
  ::XcursorImage* m_ximage = nullptr;
};

// Cache of system cursors
std::array<CursorRef, int(NativeCursor::Cursors)> g_nativeCursors;
std::unique_ptr<XCursorImageX11> g_cachedCursorImage;

SystemX11::SystemX11()
{
  // Load X11 libraries.
  X11::instance();
}

SystemX11::~SystemX11()
{
  g_nativeCursors.fill(nullptr);
  g_cachedCursorImage.reset();
  destroyInstance();
}

CursorRef SystemX11::getNativeCursor(NativeCursor cursor)
{
  const int i = int(cursor);
  if (i < 0 || i >= int(NativeCursor::Cursors))
    return nullptr;
  if (g_nativeCursors[i].get())
    return g_nativeCursors[i];

  auto* x11 = X11::instance();
  ::Display* display = x11->display();
  ::Cursor xcursor = X11_None;
  int xfontcursor = -1;
  switch (cursor) {
    case NativeCursor::Hidden: {
      char data = 0;
      const Pixmap image =
        x11->XCreateBitmapFromData(display, DefaultRootWindow(display), (char*)&data, 1, 1);

      XColor color;
      xcursor = x11->XCreatePixmapCursor(display, image, image, &color, &color, 0, 0);

      x11->XFreePixmap(display, image);
      break;
    }
    case NativeCursor::Arrow:     xfontcursor = XC_arrow; break;
    case NativeCursor::Crosshair: xfontcursor = XC_crosshair; break;
    case NativeCursor::IBeam:     xfontcursor = XC_xterm; break;
    case NativeCursor::Wait:      xfontcursor = XC_watch; break;
    case NativeCursor::Link:      xfontcursor = XC_hand1; break;
    case NativeCursor::Help:      xfontcursor = XC_question_arrow; break;
    case NativeCursor::Forbidden: xfontcursor = XC_X_cursor; break;
    case NativeCursor::Move:      xfontcursor = XC_fleur; break;
    case NativeCursor::SizeN:     xfontcursor = XC_top_side; break;
    case NativeCursor::SizeNS:    xfontcursor = XC_sb_v_double_arrow; break;
    case NativeCursor::SizeS:     xfontcursor = XC_bottom_side; break;
    case NativeCursor::SizeW:     xfontcursor = XC_left_side; break;
    case NativeCursor::SizeE:     xfontcursor = XC_right_side; break;
    case NativeCursor::SizeWE:    xfontcursor = XC_sb_h_double_arrow; break;
    case NativeCursor::SizeNW:    xfontcursor = XC_top_left_corner; break;
    case NativeCursor::SizeNE:    xfontcursor = XC_top_right_corner; break;
    case NativeCursor::SizeSW:    xfontcursor = XC_bottom_left_corner; break;
    case NativeCursor::SizeSE:    xfontcursor = XC_bottom_right_corner; break;
  }
  if (xfontcursor >= 0)
    xcursor = x11->XCreateFontCursor(display, xfontcursor);

  return g_nativeCursors[i] = make_ref<CursorX11>(xcursor);
}

CursorRef SystemX11::makeCursor(const Surface* surface, const gfx::Point& focus, const int scale)
{
  ASSERT(surface);
  auto* x11 = X11::instance();
  auto* xcursorlib = x11->xcursor();
  ::Display* display = x11->display();

  // This X11 server doesn't support ARGB cursors.
  if (!xcursorlib->XcursorSupportsARGB(display))
    return nullptr;

  SurfaceFormatData format;
  surface->getFormat(&format);

  // Only for 32bpp surfaces
  if (format.bitsPerPixel != 32)
    return nullptr;

  const int w = scale * surface->width();
  const int h = scale * surface->height();

  if (!g_cachedCursorImage)
    g_cachedCursorImage = std::make_unique<XCursorImageX11>();

  ::Cursor xcursor = X11_None;
  ::XcursorImage* image = g_cachedCursorImage->recreate(w, h);
  if (image != X11_None) {
    XcursorPixel* dst = image->pixels;
    for (int y = 0; y < h; ++y) {
      const uint32_t* src = (const uint32_t*)surface->getData(0, y / scale);
      for (int x = 0, u = 0; x < w; ++x, ++dst) {
        const uint32_t c = *src;
        *dst = (((c & format.alphaMask) >> format.alphaShift) << 24) |
               (((c & format.redMask) >> format.redShift) << 16) |
               (((c & format.greenMask) >> format.greenShift) << 8) |
               (((c & format.blueMask) >> format.blueShift));
        if (++u == scale) {
          u = 0;
          ++src;
        }
      }
    }

    // We have to limit the focus position inside the cursor area to
    // avoid crash from XcursorImageLoadCursor():
    //
    //   X Error of failed request:  BadMatch (invalid parameter attributes)
    //     Major opcode of failed request:  138 (RENDER)
    //     Minor opcode of failed request:  27 (RenderCreateCursor)
    image->xhot = std::clamp(scale * focus.x + scale / 2, 0, w - 1);
    image->yhot = std::clamp(scale * focus.y + scale / 2, 0, h - 1);
    xcursor = xcursorlib->XcursorImageLoadCursor(display, image);
  }

  return make_ref<CursorX11>(xcursor);
}

gfx::Point SystemX11::mousePosition() const
{
  auto* x11 = X11::instance();
  int rootx, rooty, x, y;
  unsigned int mask;
  ::Display* display = x11->display();
  ::Window root = x11->XDefaultRootWindow(display);
  ::Window child;
  if (!x11->XQueryPointer(display, root, &root, &child, &rootx, &rooty, &x, &y, &mask)) {
    rootx = rooty = 0;
  }
  return gfx::Point(rootx, rooty);
}

void SystemX11::setMousePosition(const gfx::Point& screenPosition)
{
  // TODO
}

gfx::Color SystemX11::getColorFromScreen(const gfx::Point& screenPosition) const
{
  auto* x11 = X11::instance();
  ::Display* display = x11->display();
  int screen = x11->XDefaultScreen(display);
  ::Window root = x11->XRootWindow(display, screen);

  XImage* image =
    x11->XGetImage(display, root, screenPosition.x, screenPosition.y, 1, 1, AllPlanes, ZPixmap);
  if (image) {
    XColor color;
    color.pixel = XGetPixel(image, 0, 0);
    XDestroyImage(image);

    x11->XQueryColor(display, x11->XDefaultColormap(display, screen), &color);

    // Each red/green/blue channel is 16-bit, so we have to convert to 8-bit.
    return gfx::rgba(color.red >> 8, color.green >> 8, color.blue >> 8);
  }
  return gfx::ColorNone;
}

ScreenRef SystemX11::primaryScreen()
{
  auto* x11 = X11::instance();
  MonitorsX11* monitors = x11->monitors();
  const int nmonitors = monitors->numMonitors();

  // We have to search for the primary monitor
  for (int i = 0; i < nmonitors; ++i) {
    if (monitors->monitorInfo(i).primary)
      return make_ref<ScreenX11>(i);
  }

  // If there is no primary monitor (or Xrandr returns 0 monitors,
  // or no primary monitor as in the xvfb-run case), we use a dummy
  // ScreenX11() for the XDefaultScreen() anyway.
  return make_ref<ScreenX11>(0);
}

void SystemX11::listScreens(ScreenList& list)
{
  auto* x11 = X11::instance();
  const int nmonitors = x11->monitors()->numMonitors();
  if (nmonitors > 1) {
    for (int i = 0; i < nmonitors; ++i)
      list.push_back(make_ref<ScreenX11>(i));
  }
  else {
    // Dummy screen pointer to interact with the XDefaultScreen()
    list.push_back(make_ref<ScreenX11>(0));
  }
}

std::unique_ptr<GpuContext> SystemX11::makePlatformGpuContext()
{
  auto* x11 = X11::instance();
  return std::make_unique<GLContextGLX>(x11, x11->display());
}

SystemRef System::makeX11()
{
  return make_ref<SystemX11>();
}

} // namespace os
