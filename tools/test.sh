#!/bin/bash
# PC tests, no 3DS needed. Run from anywhere: tools/test.sh
set -euo pipefail
cd "$(dirname "$0")/.."
out=$(mktemp -d)
g++ -Wall -o "$out/test_pk7" test_pk7.cpp && "$out/test_pk7"
g++ -Wall -o "$out/test_hunt" test_hunt.cpp && "$out/test_hunt"
g++ -Wall -o "$out/test_encounter" test_encounter.cpp && "$out/test_encounter"
g++ -Wall -o "$out/test_ui" test_ui.cpp && "$out/test_ui" > /dev/null
"${PYTHON:-python3}" test_receiver.py
if ls tests/battles/*.irk >/dev/null 2>&1; then  # recordings from tools/azahar/record.py, only local for now
    g++ -Wall -o "$out/test_replay" test_replay.cpp && "$out/test_replay" tests/battles/*.irk
fi
rm -rf "$out"
echo "all tests passed"
