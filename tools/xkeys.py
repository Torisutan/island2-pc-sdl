#!/usr/bin/env python3
"""Presses keys on the X display in DISPLAY. usage: xkeys.py <seconds>:<key>[:<seconds held>] ...
The times count from the start; names of keys are those of X (Return, Up, space, Control_L)."""
import ctypes, sys, time

x = ctypes.CDLL("libX11.so.6")
test = ctypes.CDLL("libXtst.so.6")
x.XOpenDisplay.restype = ctypes.c_void_p
x.XStringToKeysym.restype = ctypes.c_ulong
x.XKeysymToKeycode.argtypes = [ctypes.c_void_p, ctypes.c_ulong]
x.XFlush.argtypes = [ctypes.c_void_p]
test.XTestFakeKeyEvent.argtypes = [ctypes.c_void_p, ctypes.c_uint, ctypes.c_int, ctypes.c_ulong]

start = time.monotonic()
display = x.XOpenDisplay(None)
if not display:
    sys.exit("no display")
events = []
for argument in sys.argv[1:]:
    when, key, *held = argument.split(":")
    symbol = x.XStringToKeysym(key.encode())
    code = x.XKeysymToKeycode(display, symbol) if symbol else 0
    if not code:
        sys.exit("unknown key " + key)
    events += [(float(when), code, 1), (float(when) + float(held[0] if held else 0.2), code, 0)]
for when, code, down in sorted(events):
    time.sleep(max(0, start + when - time.monotonic()))
    test.XTestFakeKeyEvent(display, code, down, 0)
    x.XFlush(display)
