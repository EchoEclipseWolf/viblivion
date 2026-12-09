#!/bin/sh
# Zip Oblivion.nro with the licence texts of what is linked into it, laid out as switch/oblivion/ for the SD card
# root. The game data is not included: copy your own Data folder next to the .nro.
# Usage: package.sh [build-dir] [nvk-dir] [glslang-dir] [ffmpeg-dir]
set -e

HERE=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
ROOT=$(CDPATH= cd -- "$HERE/../.." && pwd)
BUILD="${1:-$ROOT/build/switch}"
NVK="${2:-$ROOT/build/nvk-switch}"
GLSLANG="${3:-$ROOT/build/glslang-switch}"
FFMPEG="${4:-$ROOT/build/ffmpeg-switch}"
DKP="${DEVKITPRO:-/opt/devkitpro}"

[ -f "$BUILD/Oblivion.nro" ] || { echo "package.sh: no $BUILD/Oblivion.nro" >&2; exit 1; }
STAGE=$(mktemp -d)
trap 'rm -rf "$STAGE"' EXIT INT TERM
OUT="$STAGE/switch/oblivion"
L="$OUT/licenses"
mkdir -p "$L"
cp "$BUILD/Oblivion.nro" "$OUT/"
# Pipelines a tour with the shipped preset built, prewarmed from the first launch; reseed when the manifest format changes.
mkdir -p "$OUT/VkShaders"
cp "$HERE/pipelines.manifest" "$OUT/VkShaders/"
cp "$HERE"/licenses/*.txt "$L/"
cp "$ROOT/src/NativeMods/Luau/"*-LICENSE.txt "$L/"
cp -R "$NVK/licenses" "$L/nvk"
cp "$GLSLANG/LICENSE.txt" "$L/glslang.txt"
cp "$FFMPEG/LICENSE.txt" "$L/ffmpeg.txt"
sed -n '1,/\*\//p' "$ROOT/src/ThirdParty/sse2neon/sse2neon.h" > "$L/sse2neon.txt"
sed -n '1,/\*\//p' "$DKP/portlibs/switch/include/SDL2/SDL.h" > "$L/sdl2.txt"

mkdir -p "$ROOT/dist"
rm -f "$ROOT/dist/oblivion-switch.zip"
(cd "$STAGE" && zip -qrX "$ROOT/dist/oblivion-switch.zip" switch)
echo "==> dist/oblivion-switch.zip"
