#!/usr/bin/env bash
# Minimal LGPL shared FFmpeg for the movie player: Bink demuxer and decoders, file protocol, swscale.
#   build_ffmpeg.sh <target> <prefix>
# Targets: win64 (mingw-w64 cross), linux-x86_64, switch (static, devkitA64 in $DEVKITPRO); linux-aarch64 and
# macos-arm64 are set up but untested.
# Needs: curl, xz, make, nasm (x86), and a C compiler for the target. Source cache: $FFMPEG_CACHE.
set -euo pipefail

VER=7.1.5
SHA256=de668509caf9e35e3cd162473441fdb29538c6d96ed080292b3cf9e6fc5d558f
URL=https://ffmpeg.org/releases/ffmpeg-$VER.tar.xz

[ $# -eq 2 ] || { echo "usage: $0 <win64|linux-x86_64|linux-aarch64|macos-arm64|switch> <prefix>" >&2; exit 2; }
TARGET=$1
PREFIX=$2
CACHE=${FFMPEG_CACHE:-$HOME/.cache/ffmpeg-min}
JOBS=${JOBS:-$(getconf _NPROCESSORS_ONLN)}

# Swresample is off: MovieDecoder converts the decoders' sample formats itself.
# No --enable-small: -Os decodes Bink about 20% slower for 0.6 MB.
COMMON=(
    --disable-everything --disable-programs --disable-doc --disable-network --disable-autodetect
    --disable-avdevice --disable-avfilter --disable-postproc --disable-swresample
    --enable-shared --disable-static --disable-debug
    --enable-decoder=bink,binkaudio_rdft,binkaudio_dct --enable-demuxer=bink --enable-protocol=file
    --enable-swscale
)
case $TARGET in
win64)
    TARGET_FLAGS=(--enable-cross-compile --target-os=mingw32 --arch=x86_64 --cross-prefix=x86_64-w64-mingw32-
                  --enable-w32threads --extra-ldflags=-static-libgcc) ;;
linux-x86_64)
    TARGET_FLAGS=(--enable-pthreads) ;;
linux-aarch64)   # handheld; cross from x86-64 with gcc-aarch64-linux-gnu, NEON stays on
    TARGET_FLAGS=(--enable-cross-compile --target-os=linux --arch=aarch64 --cross-prefix=aarch64-linux-gnu-
                  --enable-pthreads) ;;
switch)          # Horizon: static, no threads (one decoder at a time), libnx for the C library's system calls
    DKP=${DEVKITPRO:-/opt/devkitpro}
    TARGET_FLAGS=(--enable-cross-compile --target-os=none --arch=aarch64
                  --cross-prefix=$DKP/devkitA64/bin/aarch64-none-elf- --enable-static --disable-shared
                  --disable-pthreads --disable-runtime-cpudetect
                  "--extra-cflags=-march=armv8-a+crc+crypto -mtune=cortex-a57 -mtp=soft -fPIE -D__SWITCH__ -I$DKP/libnx/include"
                  "--extra-ldflags=-specs=$DKP/libnx/switch.specs -fPIE -L$DKP/libnx/lib" --extra-libs=-lnx) ;;
macos-arm64)     # native on the Mac
    TARGET_FLAGS=(--target-os=darwin --arch=arm64 --enable-pthreads --install-name-dir=@rpath
                  --extra-cflags=-mmacosx-version-min=13.3 --extra-ldflags=-mmacosx-version-min=13.3) ;;
*)
    echo "unknown target $TARGET" >&2; exit 2 ;;
esac

sha() { if command -v sha256sum >/dev/null; then sha256sum "$1"; else shasum -a 256 "$1"; fi | cut -d' ' -f1; }

mkdir -p "$CACHE"
TARBALL=$CACHE/ffmpeg-$VER.tar.xz
if [ ! -f "$TARBALL" ] || [ "$(sha "$TARBALL")" != $SHA256 ]; then
    curl -sSfL -o "$TARBALL.part" "$URL"
    got=$(sha "$TARBALL.part")
    [ "$got" = $SHA256 ] || { echo "SHA-256 mismatch: got $got" >&2; rm -f "$TARBALL.part"; exit 1; }
    mv "$TARBALL.part" "$TARBALL"
fi
SRC=$CACHE/ffmpeg-$VER
rm -rf "$SRC" "$CACHE/build-$TARGET"
tar -xJf "$TARBALL" -C "$CACHE"
mkdir -p "$CACHE/build-$TARGET"
cd "$CACHE/build-$TARGET"

FLAGS=("${COMMON[@]}" "${TARGET_FLAGS[@]}")
# Prefix / and DESTDIR at install: libavutil keeps the configure line, so no build-machine path goes into it.
"$SRC/configure" --prefix=/ "${FLAGS[@]}" > configure.log
make -j"$JOBS" > make.log 2>&1 || { tail -30 make.log >&2; exit 1; }
rm -rf "$PREFIX"
make install DESTDIR="$PREFIX" > install.log 2>&1
rm -rf "$PREFIX/share" "$PREFIX/lib/pkgconfig"
cp "$SRC/COPYING.LGPLv2.1" "$PREFIX/LICENSE.txt"
printf 'FFmpeg %s %s\nsha256 %s\nconfigure %s\n' "$VER" "$URL" $SHA256 "${FLAGS[*]}" > "$PREFIX/VERSION.txt"
echo "installed FFmpeg $VER ($TARGET) in $PREFIX"
