#!/usr/bin/env python3
# ixi audio — checks the standalone maximise / restore under KWin (KDE), headless.
# Usage (needs xvfb, kwin_x11, dbus, python3-xlib, imagemagick):
#   export XDG_RUNTIME_DIR=$(mktemp -d)
#   xvfb-run -a -s "-screen 0 1920x1080x24" dbus-run-session -- sh -c \
#     'kwin_x11 --replace >/dev/null 2>&1 & sleep 4; HOME=$(mktemp -d) <path to standalone> & sleep 5; \
#      python3 kwin-maximise-check.py <out dir> [x y [x2 y2]]'
# First run without coordinates: it saves <out dir>/window.png; find the maximise button (+) there,
# then run again with its position (x y) and the position of the button once maximised (x2 y2).
# Prints the window size before, after maximise and after restore (restore must give the first size).
import sys, time, subprocess
from Xlib import X, display
from Xlib.ext import xtest
out = sys.argv[1]
d = display.Display(); root = d.screen().root
win = [c for c in root.query_tree().children if c.get_geometry().width > 400][-1]
def size(): g = win.get_geometry(); return (g.width, g.height)
def shot(name): subprocess.run(['import', '-window', 'root', f'{out}/{name}.png'])
def click(x, y):
    xtest.fake_input(d, X.MotionNotify, x=x, y=y); d.sync(); time.sleep(0.2)
    xtest.fake_input(d, X.ButtonPress, 1); d.sync(); time.sleep(0.1)
    xtest.fake_input(d, X.ButtonRelease, 1); d.sync(); time.sleep(2)
print('window', *size()); shot('window')
if len(sys.argv) > 3:
    click(int(sys.argv[2]), int(sys.argv[3])); print('maximised', *size()); shot('maximised')
if len(sys.argv) > 5:
    click(int(sys.argv[4]), int(sys.argv[5])); print('restored', *size()); shot('restored')
