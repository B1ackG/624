#!/bin/sh

### QT Environment Variables ###
export QT_QPA_EVDEV_TOUCHSCREEN_PARAMETERS="/dev/input/event2"
export QT_QPA_EGLFS_INTEGRATION=none
export QTWEBENGINE_DISABLE_SANDBOX="1"
export QT_QPA_EVDEV_MOUSE_PARAMETERS="/dev/input/event1:/dev/input/event3"
export QT_QPA_EVDEV_KEYBOARD_PARAMETERS="/dev/input/event0"
export QT_QPA_PLATFORM=wayland
#export QT_QPA_FB_TSLIB="1"
