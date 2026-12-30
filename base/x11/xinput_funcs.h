// LAF Base Library
// Copyright (c) 2026-present Igara Studio S.A.
//
// This file is released under the terms of the MIT license.
// Read LICENSE.txt for more information.

LAF_XINPUT_FUNC(XListInputDevices, XDeviceInfo* (*)(::Display*, int*));
LAF_XINPUT_FUNC(XFreeDeviceList, void (*)(XDeviceInfo*));
LAF_XINPUT_FUNC(XOpenDevice, XDevice* (*)(::Display*, XID));
LAF_XINPUT_FUNC(XCloseDevice, int (*)(::Display*, XDevice*));
LAF_XINPUT_FUNC(XSelectExtensionEvent, int (*)(::Display*, ::Window, XEventClass*, int));
