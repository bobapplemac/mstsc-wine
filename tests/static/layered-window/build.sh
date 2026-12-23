#!/bin/sh
set -e
here=$(cd "$(dirname "$0")" && pwd)
out=${1:-$here/out}
mkdir -p "$out"
x86_64-w64-mingw32-gcc -O2 -Wall "$here/layered-window.c" -o "$out/layered-window.exe" -luser32 -lgdi32
