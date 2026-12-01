#!/bin/bash
# Mesa's dozen driver (Vulkan on D3D12) for WSL2, built alone and installed to /opt/mesa-dzn beside the system Mesa.
# Ubuntu's Mesa ships no dozen, so WSL falls back to lavapipe on the CPU. Run as root inside the distro:
#   bash toolchain/tools/build_mesa_dzn.sh
# Then run the game with VK_ICD_FILENAMES=/opt/mesa-dzn/share/vulkan/icd.d/dzn_icd.x86_64.json.
# The sources and build tree are removed afterwards; only the install stays (a few MB).
set -euo pipefail
V=25.2.8                     # pinned; the system Mesa on Ubuntu 24.04 is the same release
SHA256=097842f3e49d996868b38688db87b006f7d4541e93ce86d2f341d8b3e7be7c93   # the archive publishes only a .sig
PREFIX=/opt/mesa-dzn
WORK=$(mktemp -d /tmp/mesa-dzn.XXXXXX)
trap 'rm -rf "$WORK"' EXIT

export DEBIAN_FRONTEND=noninteractive
apt-get install -y -qq --no-install-recommends python3-venv curl ca-certificates xz-utils bison flex pkg-config \
    glslang-tools directx-headers-dev libdrm-dev libwayland-dev wayland-protocols libx11-dev libxext-dev \
    libxfixes-dev libx11-xcb-dev libxcb-dri3-dev libxcb-present-dev libxcb-shm0-dev libxcb-randr0-dev \
    libxshmfence-dev libxrandr-dev libexpat1-dev libzstd-dev libelf-dev zlib1g-dev > /dev/null
apt-get clean

# Mesa 25.2 needs a newer meson than Ubuntu's 1.3; a private venv keeps it out of the system Python.
python3 -m venv "$WORK/venv"
"$WORK/venv/bin/pip" install -q meson==1.6.1 mako==1.3.6 pyyaml packaging
export PATH="$WORK/venv/bin:$PATH"

cd "$WORK"
curl -sSfLO "https://archive.mesa3d.org/mesa-$V.tar.xz"
echo "$SHA256  mesa-$V.tar.xz" | sha256sum -c -
tar xf "mesa-$V.tar.xz"
cd "mesa-$V"
meson setup build --prefix="$PREFIX" --buildtype=release \
    -Dvulkan-drivers=microsoft-experimental -Dgallium-drivers= -Dplatforms=x11,wayland \
    -Dopengl=false -Dgles1=disabled -Dgles2=disabled -Degl=disabled -Dglx=disabled \
    -Dllvm=disabled -Dvalgrind=disabled -Dlibunwind=disabled -Dvideo-codecs= -Dbuild-tests=false > "$WORK/setup.log"
ninja -C build install > "$WORK/build.log"
ls "$PREFIX"/share/vulkan/icd.d/
