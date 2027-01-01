#!/bin/bash
# Takes the README pictures in the test Azahar and puts them together.
# Usage: AZAHAR_DIR=... tools/azahar/pictures.sh en|de [output folder, default: shots/pictures]
# Needs the same save as smoke.sh (next to tall grass, PREWALK steps to reach it).
# Replaces the hunts of the test Azahar with example data. Copy the results to docs/ yourself.
set -euo pipefail
here=$(cd "$(dirname "$0")" && pwd)
L=${1:?en or de}
out=${2:-$here/shots/pictures}
py=${PYTHON:-python}
data=$AZAHAR_DIR/user/sdmc/luma/plugins/Irokira
rc() { "$py" "$here/rc.py" "$@"; }
shot() { echo "$L-$1"; }
title() { rc wait 24 key START wait 4 key A wait 9; }
settings() { printf 'format=2\nactive=%s\ndisplay=2\ncorner=1\nlanguage=%s\nobs=0\npc=192.168.178.20\n' "$1" "$L"; }

# 1. A new hunt: panel, list, name, kind of hunt
rm -rf "$data"; mkdir -p "$data"
{ settings -1; echo end; } > "$data/hunts.ini"
if [ "$L" = en ]; then  # types "Inkay" / "Iscalar" on the plugin keyboard
    T="tap 32,136 60 tap 207,56 60 tap 32,136 60 tap 182,136 60 tap 207,96 60 tap 32,96 60 tap 157,56 60"
else
    T="tap 32,136 60 tap 207,56 60 tap 32,136 60 tap 57,96 60 tap 107,136 60 tap 32,96 60 tap 232,96 60 tap 32,96 60 tap 107,56 60"
fi
"$here/start.sh" >/dev/null
title
rc key L+START wait .7 shot "$(shot 1)" tap 60,210 wait 1.3 shot "$(shot 2)" tap 160,117 200 wait 1.3 $T wait .3 \
   shot "$(shot 3)" tap 282,96 60 wait 1.2 shot "$(shot 4)" tap 160,55 200 wait 1

# 2. Menu, archive and OBS with an example hunt
[ "$L" = en ] && P=Inkay || P=Iscalar
{ settings 0
  printf '[hunt]\nname=%s\ngame=usum\nmethod=wild\ncount=130\nhits=38\ntarget=686\ncharm=1\nmiss=0.973\n' "$P"
  printf 'shiny_at=0\nshiny_species=0\nphase=2\nphase_start=112\nseconds=7440\ntimed=129\nlast=0\nend\n'; } > "$data/hunts.ini"
printf '14.12.2026 18:05\tPelipper\tPelipper\t512\t512\t1\t29700\n27.12.2026 20:41\tGastrodon\t%s\t112\t112\t1\t6480\n' "$P" > "$data/finds.txt"
D=""; for i in 1 2 3 4 5 6 7 8 9; do D="$D key DOWN 60"; done
"$here/start.sh" >/dev/null
title
rc key SELECT wait 1.1 shot "$(shot m1)" key DOWN 60 key DOWN 60 key DOWN 60 key A wait 1 shot "$(shot m2)" key A wait 1 \
   shot "$(shot m3)" key B wait .5 key B wait .7 $D key A wait .9 shot "$(shot m4)" key B wait .6 key UP 60 key A wait .4 \
   shot "$(shot m5)" key A wait .3 key B wait .8

# 3. The three displays in a battle (same example hunt)
"$here/start.sh" >/dev/null
title
rc wait 5 ${PREWALK:-}
"$py" "$here/walk.py" "$data/log.txt"
rc wait 13 shot "$(shot k1)" key L+DOWN wait .4 shot "$(shot k2)" key L+DOWN wait .4 shot "$(shot k3)"

mkdir -p "$out"
"$py" "$here/strip.py" "$here/shots" "$out" "$L"
