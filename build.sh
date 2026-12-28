#!/bin/bash
# Builds irokira-release.3gx. Uses ~/devkitpro-root if it exists, otherwise /opt/devkitpro
root=$HOME/devkitpro-root
[ -d "$root" ] || root=
export DEVKITPRO=$root/opt/devkitpro
export DEVKITARM=$DEVKITPRO/devkitARM
export PATH=$DEVKITPRO/tools/bin:$DEVKITARM/bin:$PATH
cd "$(dirname "$0")" && make "$@"
