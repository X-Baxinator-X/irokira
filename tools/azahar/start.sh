#!/bin/bash
# Puts a plugin into a portable Azahar and starts the game there.
# Usage: AZAHAR_DIR=<folder with azahar.exe and user/> tools/azahar/start.sh [plugin.3gx] [sun|moon]
# Only stops an Azahar that runs from AZAHAR_DIR, not other emulators.
set -euo pipefail
: "${AZAHAR_DIR:?set AZAHAR_DIR to the portable Azahar folder}"
here=$(cd "$(dirname "$0")" && pwd)
plugin=${1:-$here/../../irokira-release.3gx}
case ${2:-sun} in
    sun)  tid=00040000001B5000 ;;
    moon) tid=00040000001B5100 ;;
    *) echo "game must be sun or moon" >&2; exit 1 ;;
esac
bin=${AZAHAR_BIN:-$AZAHAR_DIR/azahar.exe}
sd=$AZAHAR_DIR/user/sdmc
app="$sd/Nintendo 3DS/00000000000000000000000000000000/00000000000000000000000000000000/title/00040000/${tid:8:8}/content/00000000.app"
app=${app,,}  # Azahar stores the title folders in lower case
app=${app/\/nintendo 3ds\//\/Nintendo 3DS\/}

if command -v powershell >/dev/null; then
    powershell -NoProfile -Command "Get-Process azahar -EA Ignore | Where-Object Path -like '$(cygpath -w "$AZAHAR_DIR")*' | Stop-Process -Force; exit 0"
else
    pkill -f "$bin" || true
fi
sleep 1
mkdir -p "$sd/luma/plugins/$tid"
cp "$plugin" "$sd/luma/plugins/$tid/Irokira.3gx"
[ -f "$app" ] || { echo "game not installed: $app" >&2; exit 1; }
command -v cygpath >/dev/null && app=$(cygpath -m "$app")
if command -v powershell >/dev/null && [ "${AZAHAR_SHOW:-}" != 1 ]; then
    # minimized and without focus, AZAHAR_SHOW=1 shows the window
    (powershell -NoProfile -ExecutionPolicy Bypass -File "$(cygpath -w "$here/background.ps1")" -Bin "$(cygpath -w "$bin")" -App "$app" >/dev/null 2>&1 &)
else
    ("$bin" "$app" >/dev/null 2>&1 &)
fi
echo "started $tid with $(basename "$plugin")"
