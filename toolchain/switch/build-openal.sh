#!/bin/sh
# Static OpenAL Soft for the Switch build, on SDL2 audio only. devkitPro's switch-openal-soft (1.21.1) predates
# AL_SOFT_callback_buffer, which Port/SDL/AudioOpenAL.cpp streams with. Usage: build-openal.sh [dest]
# Needs clang, cmake, ninja and DEVKITPRO (toolchain-switch.cmake).
set -e

VER=1.24.3
SHA256=7e1fecdeb45e7f78722b776c5cf30bd33934b961d7fd2a11e0494e064cc631ce
HERE=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
ROOT=$(CDPATH= cd -- "$HERE/../.." && pwd)
DEST="${1:-$ROOT/build/openal-switch}"
W=$(mktemp -d)
trap 'rm -rf "$W"' EXIT INT TERM

curl -sSfL -o "$W/src.tar.gz" "https://github.com/kcat/openal-soft/archive/refs/tags/$VER.tar.gz"
echo "$SHA256  $W/src.tar.gz" | sha256sum -c - >/dev/null
tar -xzf "$W/src.tar.gz" -C "$W"
# 1.24: 1.25 needs C++20 modules (clang-scan-deps). No HRTF data (the game turns HRTF off), no dlopen (Horizon has
# none); SDL2 the only device backend.
cmake -G Ninja -S "$W/openal-soft-$VER" -B "$W/build" -DCMAKE_TOOLCHAIN_FILE="$HERE/toolchain-switch.cmake" \
    -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_PREFIX="$W/install" -DLIBTYPE=STATIC \
    -DALSOFT_UTILS=OFF -DALSOFT_EXAMPLES=OFF -DALSOFT_TESTS=OFF -DALSOFT_INSTALL_CONFIG=OFF \
    -DALSOFT_INSTALL_HRTF_DATA=OFF -DALSOFT_INSTALL_AMBDEC_PRESETS=OFF -DALSOFT_INSTALL_UTILS=OFF \
    -DALSOFT_EMBED_HRTF_DATA=OFF -DALSOFT_DLOPEN=OFF -DALSOFT_RTKIT=OFF -DALSOFT_EAX=OFF \
    -DALSOFT_BACKEND_SDL2=ON -DALSOFT_REQUIRE_SDL2=ON -DALSOFT_BACKEND_WAVE=OFF \
    >"$W/cmake.log" 2>&1 || { tail -30 "$W/cmake.log"; exit 1; }
grep -E 'Building backends|^-- +(SDL|Null)' "$W/cmake.log" || true
cmake --build "$W/build" >"$W/build.log" 2>&1 || { grep -m20 'error:' "$W/build.log" | cut -c1-300; exit 1; }
cmake --install "$W/build" >/dev/null

rm -rf "$DEST"
mkdir -p "$DEST/lib"
cp -R "$W/install/include" "$DEST/include"
cp "$W/install/lib/libopenal.a" "$DEST/lib/"
cp "$W/openal-soft-$VER/COPYING" "$DEST/LICENSE.txt"
echo "==> $DEST/lib/libopenal.a ($(wc -c < "$DEST/lib/libopenal.a") bytes)"
