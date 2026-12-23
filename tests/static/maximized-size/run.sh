#!/bin/bash
# Isolate maximization from the outer window manager and other GUI tests.
set -eu
root=$(cd "$(dirname "$0")/../../.." && pwd)
d=${3:-:11}
if DISPLAY=$d xdpyinfo >/dev/null 2>&1; then echo "$d is already in use" >&2; exit 1; fi
"$root/tests/lib/xephyr.sh" start "$d" 1024x768
DISPLAY=$d metacity --replace >"$2/metacity.log" 2>&1 &
wm=$!
trap 'kill "$wm" 2>/dev/null || true; "$root/tests/lib/xephyr.sh" stop "$d" || true' EXIT
sleep 1.5
kill -0 "$wm"
DISPLAY=$d timeout 40 "$1" "$2/maximized.exe"
