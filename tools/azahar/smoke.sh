#!/bin/bash
# Quick check in the emulator: plugin loads, all hooks are on, a wild battle is counted.
# Needs a save that stands in or next to tall grass. Changes the test hunts (+1 encounter).
# Usage: AZAHAR_DIR=... tools/azahar/smoke.sh [plugin.3gx] [sun|moon]
#   PREWALK="circle -154,0 1300"   optional rc.py steps to reach the grass from the save point
set -euo pipefail
here=$(cd "$(dirname "$0")" && pwd)
py=${PYTHON:-python}
log=$AZAHAR_DIR/user/sdmc/luma/plugins/Irokira/log.txt
"$here/start.sh" "$@"
# title screen -> continue -> in the game
"$py" "$here/rc.py" wait 28 key START wait 4 key A wait 14 ${PREWALK:-}
"$py" "$here/walk.py" "$log"
"$py" "$here/rc.py" wait 8 shot smoke

fail=0
for line in "found" "flicker fix 0" "radio hook on" "reset hook on" "button hook on" "shiny hook on"; do
    if grep -q "$line" "$log"; then echo "ok    $line"; else echo "FAIL  $line"; fail=1; fi
done
grep "found" "$log" | head -1
[ $fail = 0 ] && echo "smoke test passed, screenshot: $here/shots/smoke.png" || { echo "smoke test FAILED"; exit 1; }
