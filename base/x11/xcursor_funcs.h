// LAF Base Library
// Copyright (c) 2026-present Igara Studio S.A.
//
// This file is released under the terms of the MIT license.
// Read LICENSE.txt for more information.

LAF_XCURSOR_FUNC(XcursorImageCreate, XcursorImage* (*)(int, int));
LAF_XCURSOR_FUNC(XcursorImageDestroy, void (*)(XcursorImage*));
LAF_XCURSOR_FUNC(XcursorImageLoadCursor, Cursor (*)(Display*, const XcursorImage*));
LAF_XCURSOR_FUNC(XcursorSupportsARGB, XcursorBool (*)(Display*));
