#!/bin/bash
# Isolate pointer events from the outer window manager and other GUI tests.
set -eu
trap 'exit 1' ERR
root=$(cd "$(dirname "$0")/../../.." && pwd)
d=${3:-:12}
if DISPLAY=$d xdpyinfo >/dev/null 2>&1; then echo "$d is already in use" >&2; exit 1; fi
"$root/tests/lib/xephyr.sh" start "$d" 1024x768
DISPLAY=$d metacity --replace >"$2/metacity.log" 2>&1 &
wm=$!
trap 'kill "$wm" 2>/dev/null || true; "$root/tests/lib/xephyr.sh" stop "$d" || true' EXIT
sleep 1.5
kill -0 "$wm"
export DISPLAY=$d
testcase=${4:-move}
timeout 30 "$1" "$2/$testcase.exe" &
client=$!
timeout 20 xdotool search --sync --onlyvisible --name "^Layered $testcase test$" >/dev/null
if [[ $testcase == edge ]]; then
    xdotool mousemove 150 180 sleep .3 mousedown 1 sleep .5 mousemove 420 180 sleep .35 mouseup 1
else
    xdotool mousemove 150 110 sleep .3 mousedown 1 sleep .3 mousemove 550 310 sleep .5 mouseup 1 sleep .6 mousemove 580 360 click 1
fi
wait "$client" || exit $?
