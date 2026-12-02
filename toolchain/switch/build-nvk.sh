#!/bin/sh
# Build mesa-switch's NVK as a static libvulkan.a. Usage: build-nvk.sh [dest] [workdir]
# mesa-switch compiles NVK's Rust for the build host, so the containers must be arm64: an Apple Silicon Mac or other
# arm64 host (native), or x86-64 with qemu-user-static in binfmt_misc (many hours). Docker or podman.
set -e

HERE=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
ROOT=$(CDPATH= cd -- "$HERE/../.." && pwd)
DEST="${1:-$ROOT/build/nvk-switch}"
WORK="${2:-$ROOT/build/mesa-switch}"
SRC="$WORK/mesa"
REPO=https://github.com/danfromtico/mesa-switch.git

. "$HERE/deps.env"

sha256() { if command -v sha256sum >/dev/null 2>&1; then sha256sum; else shasum -a 256; fi | cut -c1-64; }

# The stamp covers the ref and these three scripts, so a driver built elsewhere with the same files is reused.
STAMP="$MESA_REF $(cat "$HERE/build-nvk.sh" "$HERE/package-nvk.sh" "$HERE/deps.env" | sha256)"
if [ -f "$DEST/lib/libvulkan.a" ] && [ "$(cat "$DEST/.nvk-stamp" 2>/dev/null)" = "$STAMP" ]; then
    echo "==> NVK already built in $DEST"
    exit 0
fi

ENGINE=$(command -v docker || command -v podman || true)
[ -n "$ENGINE" ] || { echo "build-nvk.sh: needs docker or podman" >&2; exit 1; }

# mesa's build-switch.sh calls docker; a shim on PATH forces arm64 images and containers.
SHIM="$WORK/shim"
rm -rf "$SHIM"
mkdir -p "$SHIM"
case "$(uname -m)" in
    aarch64|arm64) PLAT= ;;
    *)
        if ! grep -qs enabled /proc/sys/fs/binfmt_misc/qemu-aarch64; then
            echo "build-nvk.sh: x86-64 host without qemu-aarch64 in binfmt_misc" >&2
            exit 1
        fi
        PLAT="--platform linux/arm64" ;;
esac
cat > "$SHIM/docker" <<EOF
#!/bin/sh
cmd="\$1"; shift
case "\$cmd" in
    build|run) exec "$ENGINE" "\$cmd" $PLAT "\$@" ;;
    *) exec "$ENGINE" "\$cmd" "\$@" ;;
esac
EOF
chmod +x "$SHIM/docker"
export PATH="$SHIM:$PATH"

echo "==> fetching mesa-switch $MESA_REF"
rm -rf "$SRC"
mkdir -p "$SRC"
git -C "$SRC" init -q
git -C "$SRC" remote add origin "$REPO"
git -C "$SRC" fetch -q --depth 1 origin "$MESA_REF"
git -C "$SRC" -c advice.detachedHead=false checkout -q FETCH_HEAD

# Pin the base image, Rust and the Python and Cargo tools the Dockerfile leaves floating.
python3 - "$SRC/Docker.rust" "$DEVKITPRO_IMAGE" "$RUST_TOOLCHAIN" "$PY_TOOLS" "$CARGO_TOOLS" <<'PINS'
import pathlib, sys
path = pathlib.Path(sys.argv[1])
text = path.read_text()
for old, new in [
    ("FROM devkitpro/devkita64:latest", "FROM " + sys.argv[2]),
    ("--default-toolchain nightly &&", "--default-toolchain " + sys.argv[3] + " &&"),
    ("pip3 install --break-system-packages meson mako", "pip3 install --break-system-packages " + sys.argv[4]),
    ("cargo install bindgen-cli cbindgen", "cargo install --locked " + sys.argv[5]),
]:
    if text.count(old) != 1:
        sys.exit("Unexpected Mesa Dockerfile: " + old)
    text = text.replace(old, new)
path.write_text(text)
PINS
IMAGE="tes4-mesa-rust:$(sha256 < "$SRC/Docker.rust" | cut -c1-12)"
python3 - "$SRC/build-switch.sh" "$IMAGE" <<'IMAGE_NAME'
import pathlib, sys
path = pathlib.Path(sys.argv[1])
text = path.read_text()
old = 'IMAGE_NAME="devkitpro-mesa-rust"'
if text.count(old) != 1:
    sys.exit("Unexpected Mesa build script image name")
path.write_text(text.replace(old, 'IMAGE_NAME="' + sys.argv[2] + '"'))
IMAGE_NAME

echo "==> building Mesa"
(cd "$SRC" && bash ./build-switch.sh)

echo "==> packaging into $DEST"
rm -rf "$DEST"
mkdir -p "$DEST"
docker run --rm \
    -v "$SRC:/project:ro" -v "$HERE:/tools:ro" -v "$DEST:/out" \
    -e MESA_REF="$MESA_REF" -e OWNER="$(id -u):$(id -g)" \
    "$IMAGE" sh /tools/package-nvk.sh /project /out

echo "$STAMP" > "$DEST/.nvk-stamp"
docker rm -f mesa-switch-build >/dev/null 2>&1 || true
echo "==> ok: $DEST/lib/libvulkan.a"
