#!/bin/sh
# Package a mesa-switch build as one libvulkan.a object. Usage: package-nvk.sh <mesa> <out>
set -e

MESA="$1"
OUT="$2"
B="$MESA/builddir-switch"
D=/opt/devkitpro/devkitA64/bin/aarch64-none-elf
LIBS=/opt/devkitpro/portlibs/switch/lib

W=$(mktemp -d)
trap 'rm -rf "$W"' EXIT INT TERM
cd "$W"

# The whole driver; the other archives the build produces are its parts.
cp "$B/src/nouveau/vulkan/libvulkan.a" mesa-vulkan.a
# vulkan-dispatch.o is the driver already linked from members the archive also keeps, so it goes in first and alone.
"$D-ar" x mesa-vulkan.a vulkan-dispatch.o
"$D-ar" d mesa-vulkan.a vulkan-dispatch.o
# Its index lacks the Rust objects' symbols (core::panicking::*).
"$D-ranlib" mesa-vulkan.a
INPUTS="vulkan-dispatch.o mesa-vulkan.a $LIBS/libexpat.a $LIBS/libzstd.a"

"$D-nm" -g --defined-only $INPUTS 2>/dev/null | awk 'NF==3{print $3}' | sort -u > archdef.txt
"$D-nm" -g --defined-only mesa-vulkan.a 2>/dev/null \
    | awk '$2 ~ /^[TD]$/ && $3 ~ /^vk/ {print $3}' | sort -u > seeds.txt

# Weak references pull in nothing, so weakly named implementations are seeded until none is missing.
pass=0
while :; do
    pass=$((pass + 1))
    sed 's/^/-u /' seeds.txt > seed.args
    rm -f nvk.o
    "$D-ld" -r -o nvk.o @seed.args $INPUTS
    "$D-nm" -u nvk.o | awk '$1=="w"{print $2}' | sort -u > weakundef.txt
    comm -12 weakundef.txt archdef.txt > dropped.txt
    n=$(wc -l < dropped.txt | tr -d ' ')
    echo "==> pass $pass: $n implementation(s) still left out"
    [ "$n" -eq 0 ] && break
    if [ "$pass" -ge 8 ]; then
        echo "package-nvk.sh: no closure after $pass passes" >&2
        exit 1
    fi
    cat dropped.txt >> seeds.txt
    sort -u seeds.txt -o seeds.txt
done

# Only the ICD entry points stay global: the game reaches the driver through vk_icdGetInstanceProcAddr, its
# loader (volk) defines the vk* names itself, and the driver's Mesa would collide with the older one in libEGL.a.
"$D-nm" -g --defined-only nvk.o | awk 'NF==3 && $3 ~ /^vk_icd/ {print $3}' | sort -u > keep.txt
# devkitA64's newlib declares flockfile and funlockfile but only libsysbase's __-prefixed pair exists.
"$D-objcopy" --keep-global-symbols=keep.txt \
    --redefine-sym flockfile=__flockfile --redefine-sym funlockfile=__funlockfile nvk.o nvk-hidden.o

mkdir -p "$OUT/lib" "$OUT/include"
"$D-ar" rcs "$OUT/lib/libvulkan.a" nvk-hidden.o
cp -R "$MESA/include/vulkan" "$OUT/include/vulkan"

# Licence texts the bundled parts require: Mesa (MIT), zstd (BSD), expat (MIT, in its header) and the wraps
# (Rust crates).
L="$OUT/licenses"
mkdir -p "$L"
{ cat "$MESA/docs/license.rst"; echo; cat "$MESA/licenses/MIT"; } > "$L/mesa.txt"
cp /opt/devkitpro/portlibs/switch/licenses/switch-libzstd/LICENSE "$L/zstd.txt" 2>/dev/null || true
sed -n '1,/\*\//p' /opt/devkitpro/portlibs/switch/include/expat.h > "$L/expat.txt"
find "$B/subprojects" "$MESA/subprojects" -maxdepth 2 -iname 'LICENSE*' 2>/dev/null | while read -r f; do
    cp "$f" "$L/wrap-$(basename "$(dirname "$f")")-$(basename "$f").txt"
done
echo "Mesa $(cat "$MESA/VERSION") (mesa-switch ${MESA_REF:-unrecorded})" > "$OUT/VERSION.txt"
if [ -n "$OWNER" ]; then
    chown -R "$OWNER" "$OUT"
fi
echo "==> $OUT/lib/libvulkan.a: $(wc -c < "$OUT/lib/libvulkan.a" | tr -d ' ') bytes, $(wc -l < keep.txt | tr -d ' ') global vk* symbols"
