#!/usr/bin/env bash
# Usage : ./linux/run.sh [Game|Sample]
# Compile avec MinGW puis lance l'exe sous Wine.
set -euo pipefail

APP=${1:-Game}
ROOT=$(cd "$(dirname "$0")/.." && pwd)
BUILD=$ROOT/linux/build

if [ ! -f "$BUILD/CMakeCache.txt" ]; then
	cmake -S "$ROOT/linux" -B "$BUILD" -DCMAKE_TOOLCHAIN_FILE="$ROOT/linux/mingw-toolchain.cmake"
fi
cmake --build "$BUILD" --target "$APP" -j"$(nproc)"

export WINEPREFIX=${WINEPREFIX:-$HOME/.wine-cpu-engine}
export WINEDEBUG=${WINEDEBUG:--all}
cd "$BUILD"
exec wine "./$APP.exe"
