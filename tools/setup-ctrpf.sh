#!/bin/bash
# Builds and installs the exact CTRPluginFramework and 3gxtool versions Irokira is tested with.
# Needs devkitARM with libctru, git, and cmake + a host C++ compiler for 3gxtool.
# Usage: tools/setup-ctrpf.sh [work folder]   (DESTDIR=... installs below another root, for trying it out)
set -euo pipefail
CTRPF_COMMIT=df021d0e7d61e3bb7952d79b945c33d386cff162  # develop branch, tested with Irokira 1.4
# 3gxtool 1.3. Later commits write the format 3GX$0003, which the plugin loader of
# Nexus3DS and older Luma3DS refuse ("Outdated plugin loader")
TOOL_COMMIT=57e3160
: "${DEVKITPRO:?set DEVKITPRO}"
DESTDIR=${DESTDIR:-}
work=${1:-$(mktemp -d)}
mkdir -p "$work"

if [ "${SKIP_CTRPF:-}" != 1 ]; then
    git clone -q https://gitlab.com/thepixellizeross/ctrpluginframework.git "$work/ctrpf"
    git -C "$work/ctrpf" checkout -q "$CTRPF_COMMIT"
    make -C "$work/ctrpf/Library" install DESTDIR="$DESTDIR"
    # "install" only copies CTRPluginFramework*, the plugin also needs csvc.h and the other headers
    cp -rn "$work/ctrpf/Library/include/." "$DESTDIR$DEVKITPRO/libctrpf/include/"
fi

if [ "${SKIP_3GXTOOL:-}" != 1 ]; then
    git clone -q https://gitlab.com/thepixellizeross/3gxtool.git "$work/3gxtool"
    git -C "$work/3gxtool" checkout -q "$TOOL_COMMIT"
    git -C "$work/3gxtool" submodule -q update --init --recursive
    cmake -S "$work/3gxtool" -B "$work/3gxtool/build" -DCMAKE_BUILD_TYPE=Release >/dev/null
    cmake --build "$work/3gxtool/build" -j4 >/dev/null
    mkdir -p "$DESTDIR$DEVKITPRO/tools/bin"
    cp "$work/3gxtool/build/3gxtool" "$DESTDIR$DEVKITPRO/tools/bin/"
fi
echo "CTRPF and 3gxtool ready"
