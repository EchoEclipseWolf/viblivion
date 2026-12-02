#!/bin/sh
# Static glslang for the Switch build (GLSL to SPIR-V in ShadercGlslang.cpp): the front end and SPIR-V writer only,
# no optimiser, HLSL or tools, merged into one archive. Usage: build-glslang.sh [dest]
# Needs clang, cmake, ninja and DEVKITPRO (toolchain-switch.cmake).
set -e

VER=16.6.0
SHA256=9c09b901149c729df745057dafa815278aaa101b84d2b6e14f16a42de52f97f2
HERE=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
ROOT=$(CDPATH= cd -- "$HERE/../.." && pwd)
DEST="${1:-$ROOT/build/glslang-switch}"
DKP="${DEVKITPRO:-/opt/devkitpro}"
W=$(mktemp -d)
trap 'rm -rf "$W"' EXIT INT TERM

curl -sSfL -o "$W/src.tar.gz" "https://github.com/KhronosGroup/glslang/archive/refs/tags/$VER.tar.gz"
echo "$SHA256  $W/src.tar.gz" | sha256sum -c - >/dev/null
tar -xzf "$W/src.tar.gz" -C "$W"
cmake -G Ninja -S "$W/glslang-$VER" -B "$W/build" -DCMAKE_TOOLCHAIN_FILE="$HERE/toolchain-switch.cmake" \
    -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_PREFIX="$W/install" -DBUILD_SHARED_LIBS=OFF \
    -DENABLE_OPT=OFF -DENABLE_HLSL=OFF -DENABLE_GLSLANG_BINARIES=OFF -DENABLE_SPVREMAPPER=OFF \
    -DGLSLANG_TESTS=OFF -DGLSLANG_ENABLE_INSTALL=ON -DENABLE_PCH=OFF >"$W/cmake.log" || { tail -20 "$W/cmake.log"; exit 1; }
cmake --build "$W/build" >"$W/build.log" 2>&1 || { grep -m20 "error:" "$W/build.log" | cut -c1-300; exit 1; }
cmake --install "$W/build" >/dev/null

rm -rf "$DEST"
mkdir -p "$DEST/lib"
cp -R "$W/install/include" "$DEST/include"
{
    echo "CREATE $DEST/lib/libglslang-switch.a"
    for a in "$W"/install/lib/*.a; do echo "ADDLIB $a"; done
    echo "SAVE"
    echo "END"
} | "$DKP/devkitA64/bin/aarch64-none-elf-ar" -M
cp "$W/glslang-$VER/LICENSE.txt" "$DEST/LICENSE.txt"
echo "==> $DEST/lib/libglslang-switch.a ($(wc -c < "$DEST/lib/libglslang-switch.a") bytes)"
