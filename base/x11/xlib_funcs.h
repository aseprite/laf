// LAF Base Library
// Copyright (c) 2026-present Igara Studio S.A.
//
// This file is released under the terms of the MIT license.
// Read LICENSE.txt for more information.

LAF_XLIB_FUNC(XAllocSizeHints, XSizeHints* (*)());
LAF_XLIB_FUNC(XChangeProperty,
              int (*)(Display*, ::Window, Atom, Atom, int, int, const unsigned char*, int));
LAF_XLIB_FUNC(XCheckIfEvent,
              Bool (*)(Display*, XEvent*, Bool (*)(Display*, XEvent*, XPointer), XPointer));
LAF_XLIB_FUNC(XCheckWindowEvent, Bool (*)(Display*, ::Window, long, XEvent*));
LAF_XLIB_FUNC(XCloseDisplay, int (*)(Display*));
LAF_XLIB_FUNC(XCloseIM, Status (*)(XIM));
LAF_XLIB_FUNC(XConvertSelection, int (*)(Display*, Atom, Atom, Atom, ::Window, ::Time));
LAF_XLIB_FUNC(XCreateBitmapFromData,
              Pixmap (*)(Display*, Drawable, const char*, unsigned int, unsigned int));
LAF_XLIB_FUNC(XCreateColormap, Colormap (*)(Display*, ::Window, Visual*, int));
LAF_XLIB_FUNC(XCreateFontCursor, Cursor (*)(Display*, unsigned int));
LAF_XLIB_FUNC(XCreateGC, GC (*)(Display*, Drawable, unsigned long, XGCValues*));
LAF_XLIB_FUNC(XCreateIC, XIC (*)(XIM, ...));
LAF_XLIB_FUNC(XCreatePixmapCursor,
              Cursor (*)(Display*, Pixmap, Pixmap, XColor*, XColor*, unsigned int, unsigned int));
LAF_XLIB_FUNC(XCreateWindow,
              Window (*)(Display*,
                         ::Window,
                         int,
                         int,
                         unsigned int,
                         unsigned int,
                         unsigned int,
                         int,
                         unsigned int,
                         ::Visual*,
                         unsigned long,
                         ::XSetWindowAttributes*));
LAF_XLIB_FUNC(XDefaultColormap, Colormap (*)(Display*, int));
LAF_XLIB_FUNC(XDefaultRootWindow, Window (*)(Display*));
LAF_XLIB_FUNC(XDefaultScreen, int (*)(Display*));
LAF_XLIB_FUNC(XDefineCursor, int (*)(Display*, ::Window, Cursor));
LAF_XLIB_FUNC(XDestroyIC, void (*)(XIC));
LAF_XLIB_FUNC(XDestroyWindow, int (*)(Display*, ::Window));
LAF_XLIB_FUNC(XDisplayHeight, int (*)(Display*, int));
LAF_XLIB_FUNC(XDisplayWidth, int (*)(Display*, int));
LAF_XLIB_FUNC(XEventsQueued, int (*)(Display*, int));
LAF_XLIB_FUNC(XFilterEvent, Bool (*)(XEvent*, ::Window));
LAF_XLIB_FUNC(XFlush, int (*)(Display*));
LAF_XLIB_FUNC(XFree, int (*)(void*));
LAF_XLIB_FUNC(XFreeCursor, int (*)(Display*, ::Cursor));
LAF_XLIB_FUNC(XFreeGC, int (*)(Display*, ::GC));
LAF_XLIB_FUNC(XFreePixmap, int (*)(Display*, Pixmap));
LAF_XLIB_FUNC(XGetErrorText, int (*)(Display*, int, char*, int));
LAF_XLIB_FUNC(
  XGetImage,
  XImage* (*)(Display*, Drawable, int, int, unsigned int, unsigned int, unsigned long, int));
LAF_XLIB_FUNC(XGetGeometry,
              Status (*)(Display*,
                         Drawable,
                         ::Window*,
                         int*,
                         int*,
                         unsigned int*,
                         unsigned int*,
                         unsigned int*,
                         unsigned int*));
LAF_XLIB_FUNC(XGetInputFocus, int (*)(Display*, ::Window*, int*));
LAF_XLIB_FUNC(XGetWindowAttributes, Status (*)(Display*, ::Window, ::XWindowAttributes*));
LAF_XLIB_FUNC(XGetWindowProperty,
              int (*)(Display*,
                      Window,
                      Atom,
                      long,
                      long,
                      Bool,
                      Atom,
                      Atom*,
                      int*,
                      unsigned long*,
                      unsigned long*,
                      unsigned char**));
LAF_XLIB_FUNC(XGetWMName, Status (*)(Display*, ::Window, XTextProperty*));
LAF_XLIB_FUNC(XGrabPointer,
              int (*)(Display*, ::Window, Bool, unsigned int, int, int, ::Window, ::Cursor, ::Time));
LAF_XLIB_FUNC(XIconifyWindow, Status (*)(Display*, ::Window, int));
LAF_XLIB_FUNC(XInitImage, Status (*)(XImage*));
LAF_XLIB_FUNC(XInitThreads, Status (*)());
LAF_XLIB_FUNC(XInternAtom, Atom (*)(Display*, const char*, Bool));
LAF_XLIB_FUNC(XKeysymToKeycode, KeyCode (*)(Display*, KeySym));
LAF_XLIB_FUNC(XLookupKeysym, ::KeySym (*)(::XKeyEvent*, int));
LAF_XLIB_FUNC(XMapWindow, int (*)(Display*, ::Window));
LAF_XLIB_FUNC(XMatchVisualInfo, Status (*)(Display*, int, int, int, ::XVisualInfo*));
LAF_XLIB_FUNC(XMoveResizeWindow, int (*)(Display*, ::Window, int, int, unsigned int, unsigned int));
LAF_XLIB_FUNC(XNextEvent, int (*)(Display*, ::XEvent*));
LAF_XLIB_FUNC(XOpenDisplay, Display* (*)(const char*));
LAF_XLIB_FUNC(XOpenIM, XIM (*)(Display*, struct _XrmHashBucketRec*, char*, char*));
LAF_XLIB_FUNC(XPeekEvent, int (*)(Display*, XEvent*));
LAF_XLIB_FUNC(XPutBackEvent, int (*)(Display*, ::XEvent*));
LAF_XLIB_FUNC(
  XPutImage,
  int (*)(Display*, Drawable, GC, XImage*, int, int, int, int, unsigned int, unsigned int));
LAF_XLIB_FUNC(XQueryColor, int (*)(Display*, Colormap, XColor*));
LAF_XLIB_FUNC(XQueryExtension, Bool (*)(Display*, const char*, int*, int*, int*));
LAF_XLIB_FUNC(XQueryKeymap, int (*)(Display*, char[32]));
LAF_XLIB_FUNC(
  XQueryPointer,
  Bool (*)(Display*, ::Window, ::Window*, ::Window*, int*, int*, int*, int*, unsigned int*));
LAF_XLIB_FUNC(XRootWindow, Window (*)(Display*, int));
LAF_XLIB_FUNC(XSendEvent, Status (*)(Display*, ::Window, Bool, long, XEvent*));
LAF_XLIB_FUNC(XSetClassHint, int (*)(Display*, ::Window, XClassHint*));
LAF_XLIB_FUNC(XSetErrorHandler, XErrorHandler (*)(XErrorHandler));
LAF_XLIB_FUNC(XSetTransientForHint, int (*)(Display*, ::Window, ::Window));
LAF_XLIB_FUNC(XSetWMName, void (*)(Display*, ::Window, ::XTextProperty*));
LAF_XLIB_FUNC(XSetWMNormalHints, void (*)(Display*, ::Window, ::XSizeHints*));
LAF_XLIB_FUNC(XSetWMProtocols, Status (*)(Display*, ::Window, Atom*, int));
LAF_XLIB_FUNC(XSync, int (*)(Display*, Bool));
LAF_XLIB_FUNC(XTranslateCoordinates,
              Bool (*)(Display*, ::Window, ::Window, int, int, int*, int*, ::Window*));
LAF_XLIB_FUNC(XUngrabPointer, int (*)(Display*, ::Time));
LAF_XLIB_FUNC(XUnmapWindow, int (*)(Display*, ::Window));
LAF_XLIB_FUNC(Xutf8LookupString, int (*)(XIC, XKeyPressedEvent*, char*, int, KeySym*, Status*));
LAF_XLIB_FUNC(XWarpPointer,
              int (*)(Display*, ::Window, ::Window, int, int, unsigned int, unsigned int, int, int));
